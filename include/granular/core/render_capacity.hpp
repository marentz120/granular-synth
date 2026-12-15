#pragma once

#include "granular/core/types.hpp"

#include <optional>

namespace granular::core
{

// Declared render capacity for one prepared processing configuration.
//
// The maximum frame count is supplied by the caller that prepared the configuration (for
// example, the frame count its scratch storage was sized for). No product maximum is defined
// here; numeric limits remain gated on approved-target measurements.
//
// The generation identifies which prepared configuration the capacity belongs to. Matching is
// exact equality only: generations from one namespace are identities, not an ordered global
// counter, so an older *or* newer generation is treated as not current. No rollover or ordering
// policy is implied.
//
// Trivially copyable value type; safe to pass by value on any thread, including the audio
// callback. No allocation, locking or I/O.
class RenderCapacity final
{
public:
    [[nodiscard]] static constexpr std::optional<RenderCapacity> create(
        FrameCount max_frames,
        Generation generation) noexcept
    {
        if (max_frames.value == 0U)
        {
            return std::nullopt;
        }

        return RenderCapacity{max_frames, generation};
    }

    [[nodiscard]] constexpr FrameCount max_frames() const noexcept
    {
        return max_frames_;
    }

    [[nodiscard]] constexpr Generation generation() const noexcept
    {
        return generation_;
    }

    // True when a block of `frames` fits the declared capacity (inclusive upper bound).
    // A zero-frame block always fits.
    [[nodiscard]] constexpr bool admits(FrameCount frames) const noexcept
    {
        return frames.value <= max_frames_.value;
    }

    // True only when this capacity was declared for exactly the given active generation.
    [[nodiscard]] constexpr bool is_current_for(Generation active_generation) const noexcept
    {
        return generation_ == active_generation;
    }

    friend constexpr bool operator==(RenderCapacity, RenderCapacity) noexcept = default;

private:
    constexpr RenderCapacity(FrameCount max_frames, Generation generation) noexcept
        : max_frames_{max_frames},
          generation_{generation}
    {
    }

    FrameCount max_frames_;
    Generation generation_;
};

} // namespace granular::core
