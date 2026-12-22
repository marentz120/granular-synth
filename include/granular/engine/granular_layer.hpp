#pragma once
#include "granular/engine/granular_voice.hpp"
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

namespace granular::core {

// Fixed-capacity polyphonic Granular layer. Each voice is prepared off-render with its
// own caller-owned grain storage. Full pools reject notes deterministically.
class GranularLayer final {
public:
    [[nodiscard]] static std::optional<GranularLayer> create(
        std::span<GranularVoice> voices) noexcept
    {
        if (voices.empty())
            return std::nullopt;
        for (auto& voice : voices)
            voice.stop();
        return GranularLayer{voices};
    }

    [[nodiscard]] bool note_on(
        std::uint8_t note, EnvelopeParameters envelope, double playback_increment) noexcept
    {
        for (auto& voice : voices_) {
            if (!voice.is_active() && voice.note_on(note, envelope, playback_increment))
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
            voice.stop();
        rejected_note_count_ = 0U;
    }

private:
    explicit GranularLayer(std::span<GranularVoice> voices) noexcept : voices_{voices} {}
    std::span<GranularVoice> voices_;
    std::uint64_t rejected_note_count_{0U};
};

} // namespace granular::core
