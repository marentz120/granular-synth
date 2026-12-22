#pragma once
#include "granular/core/sample_buffer_view.hpp"
#include <cmath>
#include <cstddef>
#include <span>

namespace granular::core {

// Four-point cubic Hermite (Catmull-Rom) reader.
// Boundary handling is explicit: crop-clamped, periodic, or mirrored.
class CubicHermiteInterpolator final {
public:
    [[nodiscard]] static float read(std::span<const float> samples, double position) noexcept {
        if (samples.empty())
            return 0.0F;
        return read(samples, position, 0U, samples.size() - 1U);
    }

    [[nodiscard]] static float read(
        std::span<const float> samples,
        double position,
        std::size_t first_frame,
        std::size_t last_frame) noexcept
    {
        if (!valid_range(samples, position, first_frame, last_frame))
            return 0.0F;
        if (first_frame == last_frame)
            return samples[first_frame];
        if (position <= static_cast<double>(first_frame))
            return samples[first_frame];
        if (position >= static_cast<double>(last_frame))
            return samples[last_frame];

        const auto index = static_cast<std::size_t>(position);
        const auto next_index = index + 1U;
        const double y0 = static_cast<double>(samples[index]);
        const double y1 = static_cast<double>(samples[next_index]);
        const double ym1 = index <= first_frame
            ? (2.0 * y0 - y1)
            : static_cast<double>(samples[index - 1U]);
        const double y2 = next_index >= last_frame
            ? (2.0 * y1 - y0)
            : static_cast<double>(samples[next_index + 1U]);
        return interpolate(y_minus_one(ym1), y0, y1, y2, position - static_cast<double>(index));
    }

    [[nodiscard]] static float read_periodic(
        std::span<const float> samples,
        double position,
        std::size_t first_frame,
        std::size_t stop_frame) noexcept
    {
        if (samples.empty() || !std::isfinite(position) || first_frame >= stop_frame
            || stop_frame > samples.size())
            return 0.0F;
        const auto length = stop_frame - first_frame;
        if (length == 1U)
            return samples[first_frame];

        const auto last_frame = stop_frame - 1U;
        const double relative = position - static_cast<double>(first_frame);
        const double period = static_cast<double>(length);
        double phase = std::fmod(relative, period);
        if (phase < 0.0)
            phase += period;
        // Adding a tiny negative phase to period can round to period itself.
        // Keep the wrapped position inside [first_frame, stop_frame).
        if (phase >= period)
            phase = 0.0;
        // Convert the bounded relative phase before adding first_frame. Adding
        // first_frame first can round a value just below stop_frame up to the
        // exclusive boundary when the crop starts at a non-zero frame.
        const auto offset = static_cast<std::size_t>(phase);
        const auto index = first_frame + offset;
        const auto previous = offset == 0U ? last_frame : index - 1U;
        const auto next = offset + 1U == length ? first_frame : index + 1U;
        const auto next_next = offset + 2U >= length
            ? first_frame + ((offset + 2U) % length)
            : index + 2U;
        const double t = phase - static_cast<double>(offset);
        return interpolate(
            static_cast<double>(samples[previous]),
            static_cast<double>(samples[index]),
            static_cast<double>(samples[next]),
            static_cast<double>(samples[next_next]),
            t);
    }

    [[nodiscard]] static float read_mirrored(
        std::span<const float> samples,
        double position,
        std::size_t first_frame,
        std::size_t stop_frame) noexcept
    {
        if (samples.empty() || !std::isfinite(position) || first_frame >= stop_frame
            || stop_frame > samples.size())
            return 0.0F;
        const auto last_frame = stop_frame - 1U;
        if (first_frame == last_frame)
            return samples[first_frame];
        const double bounded = position < static_cast<double>(first_frame)
            ? static_cast<double>(first_frame)
            : (position > static_cast<double>(last_frame)
                ? static_cast<double>(last_frame) : position);
        const auto index = static_cast<std::size_t>(bounded);
        const auto next_index = index >= last_frame ? last_frame : index + 1U;
        const auto previous_index = index <= first_frame ? first_frame + 1U : index - 1U;
        const auto next_next_index = next_index >= last_frame
            ? last_frame - 1U : next_index + 1U;
        const double y0 = static_cast<double>(samples[index]);
        const double y1 = static_cast<double>(samples[next_index]);
        const double ym1 = static_cast<double>(samples[previous_index]);
        const double y2 = static_cast<double>(samples[next_next_index]);
        return interpolate(ym1, y0, y1, y2, bounded - static_cast<double>(index));
    }

    [[nodiscard]] static float read(
        const SampleBufferView& sample, std::size_t channel_index, double position) noexcept {
        return read(sample.channel(channel_index), position);
    }

private:
    [[nodiscard]] static bool valid_range(
        std::span<const float> samples, double position,
        std::size_t first_frame, std::size_t last_frame) noexcept
    {
        return !samples.empty() && std::isfinite(position)
            && first_frame <= last_frame && last_frame < samples.size();
    }

    [[nodiscard]] static float interpolate(
        double ym1, double y0, double y1, double y2, double t) noexcept
    {
        const double t2 = t * t;
        const double t3 = t2 * t;
        const double value = 0.5 * (
            (2.0 * y0) + (-ym1 + y1) * t
            + (2.0 * ym1 - 5.0 * y0 + 4.0 * y1 - y2) * t2
            + (-ym1 + 3.0 * y0 - 3.0 * y1 + y2) * t3);
        return static_cast<float>(value);
    }

    [[nodiscard]] static double y_minus_one(double value) noexcept { return value; }
};

} // namespace granular::core
