#pragma once

#include <array>
#include <atomic>
#include <cstddef>
#include <limits>
#include <optional>
#include <type_traits>

namespace granular::core
{

// Fixed-capacity, single-producer/single-consumer ownership-transfer channel.
//
// The queue moves handles; it does not allocate storage dynamically. T must be
// a non-throwing movable/destructible handle. For render-path use, T's move
// constructor and moved-from destructor must also be non-allocating and
// non-blocking (for example, std::unique_ptr with a non-allocating deleter).
//
// Exactly one producer may call try_push(), and exactly one consumer may call
// try_pop(). The producer/consumer roles must not change while the queue is
// active. Destroy the queue only after both sides have stopped and the queue
// has been drained; destroying queued owning handles may run their deleters.
template <typename T, std::size_t Capacity>
class SpscTransferQueue final
{
    static_assert(Capacity > 0U, "SPSC transfer queue capacity must be positive");
    static_assert(Capacity < std::numeric_limits<std::size_t>::max(),
                  "SPSC transfer queue capacity is too large");
    static_assert(std::atomic<std::size_t>::is_always_lock_free,
                  "SPSC transfer queue requires always-lock-free size_t atomics");
    static_assert(std::is_nothrow_move_constructible_v<T>,
                  "SPSC transfer queue values must be nothrow move constructible");
    static_assert(std::is_nothrow_destructible_v<T>,
                  "SPSC transfer queue values must be nothrow destructible");

public:
    static constexpr std::size_t capacity = Capacity;

    SpscTransferQueue() noexcept = default;

    SpscTransferQueue(const SpscTransferQueue&) = delete;
    SpscTransferQueue& operator=(const SpscTransferQueue&) = delete;
    SpscTransferQueue(SpscTransferQueue&&) = delete;
    SpscTransferQueue& operator=(SpscTransferQueue&&) = delete;

    // On failure, value is left untouched and ownership remains with producer.
    [[nodiscard]] bool try_push(T&& value) noexcept
    {
        const auto write = write_index_.load(std::memory_order_relaxed);
        const auto next = next_index(write);
        if (next == read_index_.load(std::memory_order_acquire))
        {
            return false;
        }

        slots_[write].emplace(static_cast<T&&>(value));
        write_index_.store(next, std::memory_order_release);
        return true;
    }

    // Returns an empty optional when no item is available. Ownership moves to
    // the consumer; the queue's moved-from slot is cleared before it is reused.
    [[nodiscard]] std::optional<T> try_pop() noexcept
    {
        const auto read = read_index_.load(std::memory_order_relaxed);
        if (read == write_index_.load(std::memory_order_acquire))
        {
            return std::nullopt;
        }

        std::optional<T> result;
        result.emplace(static_cast<T&&>(*slots_[read]));
        slots_[read].reset();
        read_index_.store(next_index(read), std::memory_order_release);
        return result;
    }

private:
    [[nodiscard]] static constexpr std::size_t next_index(std::size_t index) noexcept
    {
        return index == Capacity ? 0U : index + 1U;
    }

    // One sentinel slot distinguishes full from empty; Capacity is the usable
    // number of entries. Indices remain in [0, Capacity], avoiding counter-wrap
    // ambiguity for arbitrary compile-time capacities.
    std::array<std::optional<T>, Capacity + 1U> slots_{};
    alignas(std::atomic<std::size_t>) std::atomic<std::size_t> write_index_{0U};
    alignas(std::atomic<std::size_t>) std::atomic<std::size_t> read_index_{0U};
};

} // namespace granular::core
