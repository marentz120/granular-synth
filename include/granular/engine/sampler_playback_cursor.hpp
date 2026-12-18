#pragma once
#include "granular/core/interpolation.hpp"
#include <cmath>
#include <cstddef>
#include <optional>

namespace granular::core {

// Single-head, one-shot sampler playback primitive.
// Playback increment is expressed in source frames per output frame and supplied by the caller.
// Voice envelopes, looping, sample-rate policy and polyphony are separate engine layers.
class SamplerPlaybackCursor final {
public:
    [[nodiscard]] static std::optional<SamplerPlaybackCursor> create(
        SampleBufferView sample,
        std::size_t start_frame,
        std::size_t stop_frame,
        double initial_position,
        double playback_increment) noexcept
    {
        if (start_frame >= stop_frame || stop_frame > sample.frames().value
            || !std::isfinite(initial_position) || !std::isfinite(playback_increment)
            || playback_increment == 0.0
            || initial_position < static_cast<double>(start_frame)
            || initial_position >= static_cast<double>(stop_frame))
            return std::nullopt;

        return SamplerPlaybackCursor{
            sample, start_frame, stop_frame, initial_position, playback_increment};
    }

    // Produces one stereo frame. Mono assets are centered by equal-level duplication.
    // Returns false once the playhead has left the exclusive crop interval [start, stop).
    [[nodiscard]] bool next_frame(float& left, float& right) noexcept {
        if (!active_) {
            left = 0.0F;
            right = 0.0F;
            return false;
        }

        const auto first = start_frame_;
        const auto last = stop_frame_ - 1U;
        const auto left_channel = sample_.channel(0U);
        left = CubicHermiteInterpolator::read(left_channel, position_, first, last);
        if (sample_.channel_count() == 2U) {
            right = CubicHermiteInterpolator::read(
                sample_.channel(1U), position_, first, last);
        } else {
            right = left;
        }

        position_ += playback_increment_;
        active_ = std::isfinite(position_)
            && position_ >= static_cast<double>(start_frame_)
            && position_ < static_cast<double>(stop_frame_);
        return true;
    }

    [[nodiscard]] bool is_active() const noexcept { return active_; }
    [[nodiscard]] double position() const noexcept { return position_; }

private:
    SamplerPlaybackCursor(
        SampleBufferView sample,
        std::size_t start_frame,
        std::size_t stop_frame,
        double initial_position,
        double playback_increment) noexcept
        : sample_{sample},
          start_frame_{start_frame},
          stop_frame_{stop_frame},
          position_{initial_position},
          playback_increment_{playback_increment}
    {
    }

    SampleBufferView sample_;
    std::size_t start_frame_{0U};
    std::size_t stop_frame_{0U};
    double position_{0.0};
    double playback_increment_{1.0};
    bool active_{true};
};

} // namespace granular::core
