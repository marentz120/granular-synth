#pragma once
#include "granular/core/interpolation.hpp"
#include <cmath>
#include <cstddef>
#include <optional>

namespace granular::core {

enum class SamplerPlaybackMode { OneShot, Wrap, Bounce };

// Single-head sampler playback primitive. Increment is source frames per output frame.
// Voice envelopes, Loop Release, polyphony and sample-rate policy are separate engine layers.
class SamplerPlaybackCursor final {
public:
    [[nodiscard]] static std::optional<SamplerPlaybackCursor> create(
        SampleBufferView sample,
        std::size_t start_frame,
        std::size_t stop_frame,
        double initial_position,
        double playback_increment) noexcept
    {
        if (!valid_crop(sample, start_frame, stop_frame)
            || !std::isfinite(initial_position) || !std::isfinite(playback_increment)
            || playback_increment == 0.0
            || initial_position < static_cast<double>(start_frame)
            || initial_position >= static_cast<double>(stop_frame))
            return std::nullopt;
        return SamplerPlaybackCursor{
            sample, start_frame, stop_frame, initial_position, playback_increment,
            SamplerPlaybackMode::OneShot, start_frame, stop_frame};
    }

    [[nodiscard]] static std::optional<SamplerPlaybackCursor> create_looping(
        SampleBufferView sample,
        std::size_t crop_start,
        std::size_t crop_stop,
        std::size_t loop_start,
        std::size_t loop_stop,
        double initial_position,
        double playback_increment,
        SamplerPlaybackMode mode) noexcept
    {
        if (!valid_crop(sample, crop_start, crop_stop)
            || loop_start < crop_start || loop_start >= loop_stop || loop_stop > crop_stop
            || (mode != SamplerPlaybackMode::Wrap && mode != SamplerPlaybackMode::Bounce)
            || !std::isfinite(initial_position) || !std::isfinite(playback_increment)
            || playback_increment == 0.0
            || initial_position < static_cast<double>(loop_start)
            || initial_position >= static_cast<double>(loop_stop))
            return std::nullopt;
        return SamplerPlaybackCursor{
            sample, crop_start, crop_stop, initial_position, playback_increment,
            mode, loop_start, loop_stop};
    }

    // Produces one stereo frame. Mono assets are centered by equal-level duplication.
    [[nodiscard]] bool next_frame(float& left, float& right) noexcept {
        if (!active_) {
            left = 0.0F;
            right = 0.0F;
            return false;
        }

        const double read_position = position();
        const auto left_samples = sample_.channel(0U);
        if (mode_ == SamplerPlaybackMode::Wrap) {
            left = CubicHermiteInterpolator::read_periodic(
                left_samples, read_position, loop_start_, loop_stop_);
        } else if (mode_ == SamplerPlaybackMode::Bounce) {
            left = CubicHermiteInterpolator::read_mirrored(
                left_samples, read_position, loop_start_, loop_stop_);
        } else {
            left = CubicHermiteInterpolator::read(
                left_samples, read_position, start_frame_, stop_frame_ - 1U);
        }

        if (sample_.channel_count() == 2U) {
            const auto right_samples = sample_.channel(1U);
            if (mode_ == SamplerPlaybackMode::Wrap) {
                right = CubicHermiteInterpolator::read_periodic(
                    right_samples, read_position, loop_start_, loop_stop_);
            } else if (mode_ == SamplerPlaybackMode::Bounce) {
                right = CubicHermiteInterpolator::read_mirrored(
                    right_samples, read_position, loop_start_, loop_stop_);
            } else {
                right = CubicHermiteInterpolator::read(
                    right_samples, read_position, start_frame_, stop_frame_ - 1U);
            }
        } else {
            right = left;
        }

        advance();
        return true;
    }

    [[nodiscard]] bool is_active() const noexcept { return active_; }

    [[nodiscard]] double position() const noexcept {
        if (mode_ == SamplerPlaybackMode::OneShot)
            return position_;
        if (mode_ == SamplerPlaybackMode::Wrap)
            return static_cast<double>(loop_start_) + loop_phase_;

        const double distance = static_cast<double>(loop_stop_ - loop_start_ - 1U);
        if (distance <= 0.0)
            return static_cast<double>(loop_start_);
        return loop_phase_ <= distance
            ? static_cast<double>(loop_start_) + loop_phase_
            : static_cast<double>(loop_start_) + (2.0 * distance - loop_phase_);
    }

private:
    [[nodiscard]] static bool valid_crop(
        const SampleBufferView& sample, std::size_t start, std::size_t stop) noexcept {
        return start < stop && stop <= sample.frames().value;
    }

    SamplerPlaybackCursor(
        SampleBufferView sample, std::size_t crop_start, std::size_t crop_stop,
        double initial_position, double increment, SamplerPlaybackMode mode,
        std::size_t loop_start, std::size_t loop_stop) noexcept
        : sample_{sample}, start_frame_{crop_start}, stop_frame_{crop_stop},
          position_{initial_position}, playback_increment_{increment}, mode_{mode},
          loop_start_{loop_start}, loop_stop_{loop_stop},
          loop_phase_{initial_position - static_cast<double>(loop_start)} {}

    void advance() noexcept {
        if (mode_ == SamplerPlaybackMode::OneShot) {
            position_ += playback_increment_;
            active_ = std::isfinite(position_)
                && position_ >= static_cast<double>(start_frame_)
                && position_ < static_cast<double>(stop_frame_);
            return;
        }

        loop_phase_ += playback_increment_;
        const double distance = static_cast<double>(loop_stop_ - loop_start_);
        const double period = mode_ == SamplerPlaybackMode::Wrap
            ? distance
            : 2.0 * static_cast<double>(loop_stop_ - loop_start_ - 1U);
        if (period <= 0.0) {
            loop_phase_ = 0.0;
            return;
        }
        loop_phase_ = std::fmod(loop_phase_, period);
        if (loop_phase_ < 0.0)
            loop_phase_ += period;
    }

    SampleBufferView sample_;
    std::size_t start_frame_{0U};
    std::size_t stop_frame_{0U};
    double position_{0.0};
    double playback_increment_{1.0};
    SamplerPlaybackMode mode_{SamplerPlaybackMode::OneShot};
    std::size_t loop_start_{0U};
    std::size_t loop_stop_{0U};
    double loop_phase_{0.0};
    bool active_{true};
};

} // namespace granular::core
