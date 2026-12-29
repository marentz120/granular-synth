#pragma once

#include "granular/core/spsc_transfer_queue.hpp"

#include <atomic>
#include <cstddef>
#include <optional>
#include <type_traits>
#include <utility>

namespace granular::core
{

enum class RenderBoundaryResult
{
    Idle,
    Activated,
    DeferredRetirementFull,
    StopAcknowledged
};

// Bounded, framework-independent ownership coordinator for one Render consumer.
// Handle moves and moved-from destruction on Render must be non-allocating and
// non-blocking. This class does not make arbitrary Handle types RT-safe.
template <typename Handle, std::size_t PublicationCapacity, std::size_t RetirementCapacity>
class RuntimeActivationCoordinator final
{
    static_assert(std::is_nothrow_move_constructible_v<Handle>,
                  "runtime handles must be nothrow move constructible");
    static_assert(std::is_nothrow_destructible_v<Handle>,
                  "runtime handles must be nothrow destructible");
    static_assert(std::atomic<bool>::is_always_lock_free,
                  "runtime stop flags require always-lock-free bool atomics");

public:
    using PublicationQueue = SpscTransferQueue<Handle, PublicationCapacity>;
    using RetirementQueue = SpscTransferQueue<Handle, RetirementCapacity>;

    RuntimeActivationCoordinator() noexcept = default;

    RuntimeActivationCoordinator(const RuntimeActivationCoordinator&) = delete;
    RuntimeActivationCoordinator& operator=(const RuntimeActivationCoordinator&) = delete;
    RuntimeActivationCoordinator(RuntimeActivationCoordinator&&) = delete;
    RuntimeActivationCoordinator& operator=(RuntimeActivationCoordinator&&) = delete;

    // Control is the sole publication producer. On full, ownership stays with Control.
    [[nodiscard]] bool try_publish(Handle&& candidate) noexcept
    {
        return publication_.try_push(std::move(candidate));
    }

    // Call exactly once per defined structural-change boundary on the sole Render thread.
    // Work is bounded to at most one publication pop and one retirement push.
    [[nodiscard]] RenderBoundaryResult render_boundary() noexcept
    {
        if (stop_requested_.load(std::memory_order_acquire))
        {
            stopped_acknowledged_.store(true, std::memory_order_release);
            return RenderBoundaryResult::StopAcknowledged;
        }

        if (!pending_)
        {
            auto candidate = publication_.try_pop();
            if (candidate)
            {
                pending_.emplace(std::move(*candidate));
            }
        }

        if (!pending_)
        {
            return RenderBoundaryResult::Idle;
        }

        if (!active_)
        {
            active_.emplace(std::move(*pending_));
            pending_.reset();
            return RenderBoundaryResult::Activated;
        }

        // try_push leaves the argument untouched when Retirement is full.
        if (!retirement_.try_push(std::move(*active_)))
        {
            return RenderBoundaryResult::DeferredRetirementFull;
        }

        active_.reset();
        active_.emplace(std::move(*pending_));
        pending_.reset();
        return RenderBoundaryResult::Activated;
    }

    // Invoke the active handle on the sole Render thread after render_boundary().
    // Do not call after render_boundary() returns StopAcknowledged. The Processor must
    // be nothrow and must itself obey the active handle's real-time contract.
    template <typename Processor>
        requires std::is_nothrow_invocable_r_v<bool, Processor&, Handle&>
    [[nodiscard]] bool process_active(Processor&& processor) noexcept
    {
        if (!active_)
            return false;
        return processor(*active_);
    }

    // Housekeeping is the sole normal-context retirement consumer.
    [[nodiscard]] std::optional<Handle> try_take_retired() noexcept
    {
        return retirement_.try_pop();
    }

    void request_stop() noexcept
    {
        stop_requested_.store(true, std::memory_order_release);
    }

    [[nodiscard]] bool stop_acknowledged() const noexcept
    {
        return stopped_acknowledged_.load(std::memory_order_acquire);
    }

    // Call only after the publication producer has actually stopped/joined.
    void mark_publication_producer_stopped_after_join() noexcept
    {
        publication_producer_stopped_.store(true, std::memory_order_release);
    }

    // Quiescent consumer-role handoff: only after Render ack AND producer join.
    // The caller becomes the sole Publication consumer and must drain off Render.
    [[nodiscard]] std::optional<Handle> try_take_published_after_stop() noexcept
    {
        if (!stop_acknowledged()
            || !publication_producer_stopped_.load(std::memory_order_acquire))
        {
            return std::nullopt;
        }
        return publication_.try_pop();
    }

    // Teardown may take Render-owned handles only after Render has acknowledged stop.
    [[nodiscard]] std::optional<Handle> take_active_after_stop() noexcept
    {
        if (!stop_acknowledged() || !active_)
        {
            return std::nullopt;
        }

        std::optional<Handle> result;
        result.emplace(std::move(*active_));
        active_.reset();
        return result;
    }

    [[nodiscard]] std::optional<Handle> take_pending_after_stop() noexcept
    {
        if (!stop_acknowledged() || !pending_)
        {
            return std::nullopt;
        }

        std::optional<Handle> result;
        result.emplace(std::move(*pending_));
        pending_.reset();
        return result;
    }

    [[nodiscard]] bool has_active_for_testing() const noexcept
    {
        return active_.has_value();
    }

    [[nodiscard]] bool has_pending_for_testing() const noexcept
    {
        return pending_.has_value();
    }

private:
    PublicationQueue publication_{};
    RetirementQueue retirement_{};
    std::optional<Handle> active_{};
    std::optional<Handle> pending_{};
    std::atomic<bool> stop_requested_{false};
    std::atomic<bool> stopped_acknowledged_{false};
    std::atomic<bool> publication_producer_stopped_{false};
};

} // namespace granular::core
