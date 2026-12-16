#pragma once

#include "granular/core/types.hpp"

#include <cstdint>

namespace granular::core::detail
{

// Provisional lifecycle primitive for the first Audio Runtime increment.
// This type models state transitions only: it does not own runtime resources,
// publish pointers, provide synchronization, or prove render-thread safety.
// Calls must currently be serialized by the coordinating non-render context.
enum class RuntimeGenerationState : std::uint8_t
{
    building,
    ready,
    published,
    active,
    retiring,
    reclaimable,
    reclaimed,
    failed,
    cancelled,
    superseded
};

class RuntimeGenerationLifecycle final
{
public:
    explicit constexpr RuntimeGenerationLifecycle(Generation generation) noexcept
        : generation_{generation}
    {
    }

    [[nodiscard]] constexpr Generation generation() const noexcept
    {
        return generation_;
    }

    [[nodiscard]] constexpr RuntimeGenerationState state() const noexcept
    {
        return state_;
    }

    [[nodiscard]] constexpr bool transition_to(RuntimeGenerationState next) noexcept
    {
        if (!is_valid_transition(state_, next))
        {
            return false;
        }

        state_ = next;
        return true;
    }

    [[nodiscard]] static constexpr bool is_valid_transition(
        RuntimeGenerationState current,
        RuntimeGenerationState next) noexcept
    {
        switch (current)
        {
        case RuntimeGenerationState::building:
            return next == RuntimeGenerationState::ready
                || next == RuntimeGenerationState::failed;
        case RuntimeGenerationState::ready:
            return next == RuntimeGenerationState::published
                || next == RuntimeGenerationState::cancelled;
        case RuntimeGenerationState::published:
            return next == RuntimeGenerationState::active
                || next == RuntimeGenerationState::superseded;
        case RuntimeGenerationState::active:
            return next == RuntimeGenerationState::retiring;
        case RuntimeGenerationState::retiring:
            return next == RuntimeGenerationState::reclaimable;
        case RuntimeGenerationState::failed:
        case RuntimeGenerationState::cancelled:
        case RuntimeGenerationState::superseded:
            return next == RuntimeGenerationState::reclaimable;
        case RuntimeGenerationState::reclaimable:
            return next == RuntimeGenerationState::reclaimed;
        case RuntimeGenerationState::reclaimed:
            return false;
        }

        return false;
    }

private:
    Generation generation_;
    RuntimeGenerationState state_{RuntimeGenerationState::building};
};

} // namespace granular::core::detail
