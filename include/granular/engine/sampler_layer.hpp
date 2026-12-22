#pragma once
#include "granular/core/adsr_envelope.hpp"
#include "granular/engine/sampler_playback_cursor.hpp"
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

namespace granular::core {

class SamplerVoice final {
public:
    [[nodiscard]] bool start(
        std::uint8_t note,
        SamplerPlaybackCursor cursor,
        EnvelopeParameters envelope,
        bool loop_release_enabled = false) noexcept
    {
        if (active_ || !cursor.is_active())
            return false;
        note_ = note;
        cursor_ = cursor;
        envelope_.note_on(envelope);
        active_ = true;
        released_ = false;
        loop_release_enabled_ = loop_release_enabled;
        release_completion_sent_ = false;
        return true;
    }

    void note_off() noexcept {
        if (!active_ || released_)
            return;
        released_ = true;
        if (cursor_)
            cursor_->note_off(loop_release_enabled_);
        envelope_.note_off();
    }

    [[nodiscard]] bool render_add(
        std::span<float> output_left,
        std::span<float> output_right) noexcept
    {
        if (output_left.size() != output_right.size())
            return false;
        if (!active_ || !cursor_)
            return true;

        for (std::size_t frame = 0U; frame < output_left.size(); ++frame) {
            float left = 0.0F;
            float right = 0.0F;
            if (!cursor_->next_frame(left, right)) {
                reset();
                break;
            }
            const float gain = envelope_.next_sample();
            output_left[frame] += left * gain;
            output_right[frame] += right * gain;
            if (released_ && !envelope_.is_active()) {
                // Loop Release controls cursor behavior during the envelope release;
                // it does not extend voice lifetime after the envelope reaches Idle.
                // Notify the cursor first, then reclaim the silent voice in both modes.
                if (loop_release_enabled_ && !release_completion_sent_) {
                    cursor_->release_complete();
                    release_completion_sent_ = true;
                }
                reset();
                break;
            }
            if (!cursor_->is_active()) {
                reset();
                break;
            }
        }
        return true;
    }

    [[nodiscard]] bool is_active() const noexcept { return active_; }
    [[nodiscard]] std::uint8_t note() const noexcept { return note_; }

    void reset() noexcept {
        cursor_.reset();
        envelope_.reset();
        active_ = false;
        released_ = false;
        loop_release_enabled_ = false;
        release_completion_sent_ = false;
        note_ = 0U;
    }

private:
    std::optional<SamplerPlaybackCursor> cursor_{};
    AdsrEnvelope envelope_{};
    std::uint8_t note_{0U};
    bool active_{false};
    bool released_{false};
    bool loop_release_enabled_{false};
    bool release_completion_sent_{false};
};

// Fixed-capacity Sampler layer. The caller owns the voice pool; a full pool rejects
// a new note deterministically instead of allocating or stealing an unapproved voice.
class SamplerLayer final {
public:
    [[nodiscard]] static std::optional<SamplerLayer> create(
        std::span<SamplerVoice> voices) noexcept
    {
        if (voices.empty())
            return std::nullopt;
        for (auto& voice : voices)
            voice.reset();
        return SamplerLayer{voices};
    }

    [[nodiscard]] bool note_on(
        std::uint8_t note,
        SamplerPlaybackCursor cursor,
        EnvelopeParameters envelope,
        bool loop_release_enabled = false) noexcept
    {
        for (auto& voice : voices_) {
            if (!voice.is_active()
                && voice.start(note, cursor, envelope, loop_release_enabled))
                return true;
        }
        ++rejected_note_count_;
        return false;
    }

    void note_off(std::uint8_t note) noexcept {
        for (auto& voice : voices_) {
            if (voice.is_active() && voice.note() == note)
                voice.note_off();
        }
    }

    [[nodiscard]] bool render_add(
        std::span<float> output_left,
        std::span<float> output_right) noexcept
    {
        if (output_left.size() != output_right.size())
            return false;
        for (auto& voice : voices_) {
            if (!voice.render_add(output_left, output_right))
                return false;
        }
        return true;
    }

    [[nodiscard]] std::size_t active_voice_count() const noexcept {
        std::size_t count = 0U;
        for (const auto& voice : voices_) {
            if (voice.is_active())
                ++count;
        }
        return count;
    }

    [[nodiscard]] std::uint64_t rejected_note_count() const noexcept {
        return rejected_note_count_;
    }

    void reset() noexcept {
        for (auto& voice : voices_)
            voice.reset();
        rejected_note_count_ = 0U;
    }

private:
    explicit SamplerLayer(std::span<SamplerVoice> voices) noexcept : voices_{voices} {}
    std::span<SamplerVoice> voices_;
    std::uint64_t rejected_note_count_{0U};
};

} // namespace granular::core
