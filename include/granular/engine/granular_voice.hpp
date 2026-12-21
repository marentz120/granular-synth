#pragma once
#include "granular/core/adsr_envelope.hpp"
#include "granular/core/interpolation.hpp"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>

namespace granular::core {

struct GrainState final {
    static constexpr std::size_t kNoIndex = std::numeric_limits<std::size_t>::max();

    double start_position{0.0};
    std::size_t age_frames{0U};
    bool active{false};

    // Intrusive active-list link, maintained by GranularVoice. Do not mutate while
    // this storage is attached to a prepared voice.
    std::size_t next_active_index{kNoIndex};
};

// Deterministic, caller-capacity-bounded granular voice kernel.
// Grain storage and window data are borrowed; callers prepare and own both off the render path.
// A running voice and its grain storage are one mutable runtime owner: do not copy a
// running voice or mutate attached grain storage.
class GranularVoice final {
public:
    [[nodiscard]] static std::optional<GranularVoice> create(
        SampleBufferView sample,
        std::span<GrainState> grain_storage,
        std::span<const float> window,
        std::size_t sample_start,
        std::size_t sample_stop,
        std::size_t grain_size_frames,
        std::size_t spawn_interval_frames,
        double initial_scan_position,
        double scan_increment,
        double default_playback_increment) noexcept
    {
        if (sample_start >= sample_stop || sample_stop > sample.frames().value
            || grain_storage.empty() || window.empty()
            || grain_size_frames == 0U || spawn_interval_frames == 0U
            || !std::isfinite(initial_scan_position)
            || !std::isfinite(scan_increment) || !std::isfinite(default_playback_increment)
            || initial_scan_position < static_cast<double>(sample_start)
            || initial_scan_position >= static_cast<double>(sample_stop))
            return std::nullopt;

        for (const float value : window) {
            if (!std::isfinite(value) || value < 0.0F || value > 1.0F)
                return std::nullopt;
        }
        for (auto& grain : grain_storage)
            grain = GrainState{};

        return GranularVoice{
            sample, grain_storage, window, sample_start, sample_stop,
            grain_size_frames, spawn_interval_frames, initial_scan_position,
            scan_increment, default_playback_increment};
    }

    // playback_increment is source frames per output frame; callers supply the
    // per-note pitch ratio (including reverse/zero increments where supported).
    [[nodiscard]] bool note_on(
        std::uint8_t note, EnvelopeParameters envelope, double playback_increment) noexcept
    {
        if (active_ || !std::isfinite(playback_increment))
            return false;
        clear_runtime();
        playback_increment_ = playback_increment;
        envelope_.note_on(envelope);
        envelope_enabled_ = true;
        gate_open_ = true;
        active_ = true;
        note_ = note;
        return true;
    }

    void note_off() noexcept {
        if (!active_ || !gate_open_)
            return;
        gate_open_ = false;
        if (!envelope_enabled_) {
            stop();
            return;
        }
        envelope_.note_off();
    }

    // Adds a block to caller-provided stereo output spans. The spans must be disjoint.
    [[nodiscard]] bool render_add(
        std::span<float> output_left,
        std::span<float> output_right) noexcept
    {
        if (output_left.size() != output_right.size())
            return false;
        if (!active_)
            return true;

        for (std::size_t frame = 0U; frame < output_left.size(); ++frame) {
            if (!gate_open_ && envelope_enabled_ && !envelope_.is_active()) {
                stop();
                break;
            }
            if (gate_open_ && samples_until_spawn_ == 0U) {
                spawn_grain();
                samples_until_spawn_ = spawn_interval_frames_;
            }

            float sum_left = 0.0F;
            float sum_right = 0.0F;
            // Visit active grains only. The intrusive list is kept in ascending
            // storage-index order to preserve the legacy floating-point accumulation order.
            std::size_t* active_link = &active_head_index_;
            while (*active_link != GrainState::kNoIndex) {
                const std::size_t grain_index = *active_link;
                auto& grain = grain_storage_[grain_index];

                const double source_position = grain.start_position
                    + static_cast<double>(grain.age_frames) * playback_increment_;
                const float window_value = window_[window_index(grain.age_frames)];
                const float left_sample = CubicHermiteInterpolator::read_periodic(
                    sample_.channel(0U), source_position, sample_start_, sample_stop_);
                float right_sample = left_sample;
                if (sample_.channel_count() == 2U) {
                    right_sample = CubicHermiteInterpolator::read_periodic(
                        sample_.channel(1U), source_position, sample_start_, sample_stop_);
                }

                sum_left += left_sample * window_value;
                sum_right += right_sample * window_value;

                ++grain.age_frames;
                if (grain.age_frames >= grain_size_frames_) {
                    // Unlink in O(1); keep active_link at the same predecessor so the
                    // next node is visited without skipping it.
                    *active_link = grain.next_active_index;
                    grain = GrainState{};
                    if (grain_index < first_free_index_)
                        first_free_index_ = grain_index;
                } else {
                    active_link = &grain.next_active_index;
                }
            }

            const float gain = envelope_enabled_ ? envelope_.next_sample() : 1.0F;
            output_left[frame] += sum_left * gain;
            output_right[frame] += sum_right * gain;

            if (samples_until_spawn_ > 0U)
                --samples_until_spawn_;

            if (!gate_open_ && envelope_enabled_ && !envelope_.is_active()) {
                stop();
                break;
            }
        }
        return true;
    }

    void reset() noexcept {
        clear_runtime();
        gate_open_ = true;
        envelope_enabled_ = false;
        active_ = true;
        note_ = 0U;
    }

    void stop() noexcept {
        clear_runtime();
        gate_open_ = false;
        envelope_enabled_ = false;
        active_ = false;
        note_ = 0U;
    }

    [[nodiscard]] bool is_active() const noexcept { return active_; }
    [[nodiscard]] std::uint8_t note() const noexcept { return note_; }

    [[nodiscard]] std::size_t active_grain_count() const noexcept {
        std::size_t count = 0U;
        for (std::size_t index = active_head_index_;
             index != GrainState::kNoIndex;
             index = grain_storage_[index].next_active_index) {
            ++count;
        }
        return count;
    }

    [[nodiscard]] std::uint64_t dropped_spawn_count() const noexcept {
        return dropped_spawn_count_;
    }

private:
    GranularVoice(
        SampleBufferView sample,
        std::span<GrainState> grain_storage,
        std::span<const float> window,
        std::size_t sample_start,
        std::size_t sample_stop,
        std::size_t grain_size_frames,
        std::size_t spawn_interval_frames,
        double initial_scan_position,
        double scan_increment,
        double default_playback_increment) noexcept
        : sample_{sample}, grain_storage_{grain_storage}, window_{window},
          sample_start_{sample_start}, sample_stop_{sample_stop},
          grain_size_frames_{grain_size_frames},
          spawn_interval_frames_{spawn_interval_frames},
          initial_scan_position_{initial_scan_position},
          scan_position_{initial_scan_position},
          scan_increment_{scan_increment},
          playback_increment_{default_playback_increment},
          default_playback_increment_{default_playback_increment}
    {
    }

    void clear_runtime() noexcept {
        std::size_t index = active_head_index_;
        while (index != GrainState::kNoIndex) {
            const std::size_t next = grain_storage_[index].next_active_index;
            grain_storage_[index] = GrainState{};
            index = next;
        }
        active_head_index_ = GrainState::kNoIndex;
        first_free_index_ = 0U;
        samples_until_spawn_ = 0U;
        scan_position_ = initial_scan_position_;
        dropped_spawn_count_ = 0U;
        envelope_.reset();
        playback_increment_ = default_playback_increment_;
    }

    [[nodiscard]] std::size_t window_index(std::size_t age) const noexcept {
        if (grain_size_frames_ <= 1U || window_.size() <= 1U)
            return 0U;
        const double normalized = static_cast<double>(age)
            / static_cast<double>(grain_size_frames_ - 1U);
        return static_cast<std::size_t>(
            normalized * static_cast<double>(window_.size() - 1U));
    }

    void spawn_grain() noexcept {
        GrainState* free_grain = nullptr;
        std::size_t free_index = first_free_index_;
        for (std::size_t index = first_free_index_; index < grain_storage_.size(); ++index) {
            if (!grain_storage_[index].active) {
                free_grain = &grain_storage_[index];
                free_index = index;
                break;
            }
        }
        if (free_grain == nullptr) {
            ++dropped_spawn_count_;
        } else {
            *free_grain = GrainState{
                scan_position_, 0U, true, GrainState::kNoIndex};

            // Advance the free cursor to the next known inactive slot. Every slot
            // below the cursor is active until retirement moves the cursor backward.
            first_free_index_ = free_index + 1U;
            while (first_free_index_ < grain_storage_.size()
                && grain_storage_[first_free_index_].active)
                ++first_free_index_;

            // Keep the active list sorted by storage index. This reproduces the
            // legacy grain accumulation order even after a low slot is reused.
            std::size_t* active_link = &active_head_index_;
            while (*active_link != GrainState::kNoIndex && *active_link < free_index) {
                active_link = &grain_storage_[*active_link].next_active_index;
            }
            free_grain->next_active_index = *active_link;
            *active_link = free_index;
        }

        const double range = static_cast<double>(sample_stop_ - sample_start_);
        double phase = std::fmod(
            scan_position_ - static_cast<double>(sample_start_) + scan_increment_, range);
        if (phase < 0.0)
            phase += range;
        // A tiny negative remainder can round up to range after wrapping.
        if (phase >= range)
            phase = 0.0;
        scan_position_ = static_cast<double>(sample_start_) + phase;
    }

    SampleBufferView sample_;
    std::span<GrainState> grain_storage_;
    std::span<const float> window_;
    std::size_t sample_start_{0U};
    std::size_t sample_stop_{0U};
    std::size_t grain_size_frames_{0U};
    std::size_t spawn_interval_frames_{0U};
    double initial_scan_position_{0.0};
    double scan_position_{0.0};
    double scan_increment_{0.0};
    double playback_increment_{1.0};
    double default_playback_increment_{1.0};
    std::size_t active_head_index_{GrainState::kNoIndex};
    // Lowest slot known to be inactive; retirement moves it backward as needed.
    std::size_t first_free_index_{0U};
    std::size_t samples_until_spawn_{0U};
    std::uint64_t dropped_spawn_count_{0U};
    AdsrEnvelope envelope_{};
    std::uint8_t note_{0U};
    bool gate_open_{true};
    bool envelope_enabled_{false};
    bool active_{true};
};

} // namespace granular::core
