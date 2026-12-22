#pragma once

#include "granular/core/types.hpp"

#include <cstdint>

namespace granular::core
{

// Value-only lifecycle model. This type does not own runtime resources, publish
// pointers, synchronize threads, or prove real-time safety. Those mechanisms
// require separate approved contracts and implementations.
enum class RuntimeLifecycleState : std::uint8_t
{
    Building,
    Ready,
    Published,
    Active,
    Retiring,
    Reclaimable,
    Failed,
    Cancelled,
    Superseded,
    Reclaimed
};

enum class RuntimeLifecycleTransition : std::uint8_t
{
    Applied,
    Rejected
};

class RuntimeLifecycle final
{
public:
    explicit constexpr RuntimeLifecycle(Generation generation) noexcept
        : generation_{generation}
    {
    }

    [[nodiscard]] constexpr Generation generation() const noexcept
    {
        return generation_;
    }

    [[nodiscard]] constexpr RuntimeLifecycleState state() const noexcept
    {
        return state_;
    }

    [[nodiscard]] constexpr bool is_abandoned() const noexcept
    {
        return state_ == RuntimeLifecycleState::Failed
            || state_ == RuntimeLifecycleState::Cancelled
            || state_ == RuntimeLifecycleState::Superseded;
    }

    [[nodiscard]] constexpr bool can_be_reclaimed() const noexcept
    {
        return state_ == RuntimeLifecycleState::Reclaimable || is_abandoned();
    }

    [[nodiscard]] constexpr bool is_reclaimed() const noexcept
    {
        return state_ == RuntimeLifecycleState::Reclaimed;
    }

    [[nodiscard]] constexpr RuntimeLifecycleTransition mark_ready() noexcept
    {
        return advance(RuntimeLifecycleState::Building, RuntimeLifecycleState::Ready);
    }

    [[nodiscard]] constexpr RuntimeLifecycleTransition mark_published() noexcept
    {
        return advance(RuntimeLifecycleState::Ready, RuntimeLifecycleState::Published);
    }

    [[nodiscard]] constexpr RuntimeLifecycleTransition mark_active() noexcept
    {
        return advance(RuntimeLifecycleState::Published, RuntimeLifecycleState::Active);
    }

    [[nodiscard]] constexpr RuntimeLifecycleTransition begin_retirement() noexcept
    {
        return advance(RuntimeLifecycleState::Active, RuntimeLifecycleState::Retiring);
    }

    [[nodiscard]] constexpr RuntimeLifecycleTransition mark_reclaimable() noexcept
    {
        return advance(RuntimeLifecycleState::Retiring, RuntimeLifecycleState::Reclaimable);
    }

    [[nodiscard]] constexpr RuntimeLifecycleTransition mark_failed() noexcept
    {
        return advance(RuntimeLifecycleState::Building, RuntimeLifecycleState::Failed);
    }

    [[nodiscard]] constexpr RuntimeLifecycleTransition mark_cancelled() noexcept
    {
        return advance(RuntimeLifecycleState::Ready, RuntimeLifecycleState::Cancelled);
    }

    [[nodiscard]] constexpr RuntimeLifecycleTransition mark_superseded() noexcept
    {
        return advance(RuntimeLifecycleState::Published, RuntimeLifecycleState::Superseded);
    }

    // Reclamation is represented as a state transition only. The caller must
    // separately prove that all non-real-time owners have released the resource.
    [[nodiscard]] constexpr RuntimeLifecycleTransition mark_reclaimed() noexcept
    {
        if (!can_be_reclaimed())
        {
            return RuntimeLifecycleTransition::Rejected;
        }

        state_ = RuntimeLifecycleState::Reclaimed;
        return RuntimeLifecycleTransition::Applied;
    }

private:
    [[nodiscard]] constexpr RuntimeLifecycleTransition advance(
        RuntimeLifecycleState expected,
        RuntimeLifecycleState next) noexcept
    {
        if (state_ != expected)
        {
            return RuntimeLifecycleTransition::Rejected;
        }

        state_ = next;
        return RuntimeLifecycleTransition::Applied;
    }

    Generation generation_{};
    RuntimeLifecycleState state_{RuntimeLifecycleState::Building};
};

} // namespace granular::core
