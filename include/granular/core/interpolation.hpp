#pragma once
#include "granular/core/sample_buffer_view.hpp"
#include <cmath>
#include <cstddef>
#include <span>

namespace granular::core {

// Four-point cubic Hermite (Catmull-Rom) reader.
// Boundary samples are extended by clamping. Loop handling belongs to playback cursors.
class CubicHermiteInterpolator final {
public:
    [[nodiscard]] static float read(std::span<const float> samples, double position) noexcept {
        if (samples.empty())
            return 0.0F;
        return read(samples, position, 0U, samples.size() - 1U);
    }

    // Reads only within the inclusive [first_frame, last_frame] crop. This prevents
    // interpolation taps from leaking across a user's sample crop boundary.
    [[nodiscard]] static float read(
        std::span<const float> samples,
        double position,
        std::size_t first_frame,
        std::size_t last_frame) noexcept
    {
        if (samples.empty() || !std::isfinite(position)
            || first_frame > last_frame || last_frame >= samples.size())
            return 0.0F;
        if (position <= static_cast<double>(first_frame))
            return samples[first_frame];
        if (position >= static_cast<double>(last_frame))
            return samples[last_frame];

        const auto index = static_cast<std::size_t>(position);
        const auto next_index = index + 1U;
        const auto previous_index = index <= first_frame ? first_frame : index - 1U;
        const auto next_next_index = next_index >= last_frame ? last_frame : next_index + 1U;

        const double ym1 = static_cast<double>(samples[previous_index]);
        const double y0 = static_cast<double>(samples[index]);
        const double y1 = static_cast<double>(samples[next_index]);
        const double y2 = static_cast<double>(samples[next_next_index]);
        const double t = position - static_cast<double>(index);
        const double t2 = t * t;
        const double t3 = t2 * t;
        const double value = 0.5 * (
            (2.0 * y0) + (-ym1 + y1) * t
            + (2.0 * ym1 - 5.0 * y0 + 4.0 * y1 - y2) * t2
            + (-ym1 + 3.0 * y0 - 3.0 * y1 + y2) * t3);
        return static_cast<float>(value);
    }

    [[nodiscard]] static float read(
        const SampleBufferView& sample, std::size_t channel_index, double position) noexcept {
        return read(sample.channel(channel_index), position);
    }
};

} // namespace granular::core
