#pragma once
#include <cmath>
#include <cstddef>
#include <optional>

namespace granular::core {

class EnvelopeParameters final {
public:
    [[nodiscard]] static std::optional<EnvelopeParameters> create(
        std::size_t attack_frames,
        std::size_t decay_frames,
        float sustain_level,
        std::size_t release_frames) noexcept
    {
        if (!std::isfinite(sustain_level) || sustain_level < 0.0F || sustain_level > 1.0F)
            return std::nullopt;
        return EnvelopeParameters{attack_frames, decay_frames, sustain_level, release_frames};
    }

    [[nodiscard]] constexpr std::size_t attack_frames() const noexcept { return attack_frames_; }
    [[nodiscard]] constexpr std::size_t decay_frames() const noexcept { return decay_frames_; }
    [[nodiscard]] constexpr float sustain_level() const noexcept { return sustain_level_; }
    [[nodiscard]] constexpr std::size_t release_frames() const noexcept { return release_frames_; }

private:
    constexpr EnvelopeParameters(
        std::size_t attack, std::size_t decay, float sustain, std::size_t release) noexcept
        : attack_frames_{attack}, decay_frames_{decay},
          sustain_level_{sustain}, release_frames_{release} {}

    std::size_t attack_frames_{0U};
    std::size_t decay_frames_{0U};
    float sustain_level_{1.0F};
    std::size_t release_frames_{0U};
};

enum class EnvelopeStage { Idle, Attack, Decay, Sustain, Release };

// Sample-accurate ADSR envelope. All durations are supplied in output frames.
class AdsrEnvelope final {
public:
    void note_on(EnvelopeParameters parameters) noexcept {
        parameters_ = parameters;
        level_ = 0.0;
        attack_remaining_ = parameters_.attack_frames();
        decay_remaining_ = parameters_.decay_frames();
        release_remaining_ = 0U;
        release_step_ = 0.0;
        stage_ = EnvelopeStage::Attack;
        if (attack_remaining_ == 0U) {
            level_ = 1.0;
            stage_ = EnvelopeStage::Decay;
        }
    }

    void note_off() noexcept {
        if (stage_ == EnvelopeStage::Idle || stage_ == EnvelopeStage::Release)
            return;
        release_remaining_ = parameters_.release_frames();
        if (release_remaining_ == 0U) {
            level_ = 0.0;
            stage_ = EnvelopeStage::Idle;
            return;
        }
        release_step_ = -level_ / static_cast<double>(release_remaining_);
        stage_ = EnvelopeStage::Release;
    }

    [[nodiscard]] float next_sample() noexcept {
        switch (stage_) {
        case EnvelopeStage::Idle:
            return 0.0F;
        case EnvelopeStage::Attack:
            if (attack_remaining_ == 0U) {
                level_ = 1.0;
                stage_ = EnvelopeStage::Decay;
            } else {
                level_ += 1.0 / static_cast<double>(parameters_.attack_frames());
                --attack_remaining_;
                if (attack_remaining_ == 0U) {
                    level_ = 1.0;
                    stage_ = EnvelopeStage::Decay;
                }
            }
            break;
        case EnvelopeStage::Decay:
            if (decay_remaining_ == 0U) {
                level_ = static_cast<double>(parameters_.sustain_level());
                stage_ = EnvelopeStage::Sustain;
            } else {
                const double delta = static_cast<double>(parameters_.sustain_level()) - 1.0;
                level_ += delta / static_cast<double>(parameters_.decay_frames());
                --decay_remaining_;
                if (decay_remaining_ == 0U) {
                    level_ = static_cast<double>(parameters_.sustain_level());
                    stage_ = EnvelopeStage::Sustain;
                }
            }
            break;
        case EnvelopeStage::Sustain:
            level_ = static_cast<double>(parameters_.sustain_level());
            break;
        case EnvelopeStage::Release:
            if (release_remaining_ == 0U) {
                level_ = 0.0;
                stage_ = EnvelopeStage::Idle;
            } else {
                level_ += release_step_;
                --release_remaining_;
                if (release_remaining_ == 0U) {
                    level_ = 0.0;
                    stage_ = EnvelopeStage::Idle;
                }
            }
            break;
        }
        return static_cast<float>(level_);
    }

    [[nodiscard]] bool is_active() const noexcept { return stage_ != EnvelopeStage::Idle; }
    [[nodiscard]] EnvelopeStage stage() const noexcept { return stage_; }
    [[nodiscard]] float level() const noexcept { return static_cast<float>(level_); }

    void reset() noexcept {
        stage_ = EnvelopeStage::Idle;
        level_ = 0.0;
        attack_remaining_ = 0U;
        decay_remaining_ = 0U;
        release_remaining_ = 0U;
        release_step_ = 0.0;
    }

private:
    EnvelopeParameters parameters_{EnvelopeParameters::create(0U, 0U, 1.0F, 0U).value()};
    EnvelopeStage stage_{EnvelopeStage::Idle};
    double level_{0.0};
    double release_step_{0.0};
    std::size_t attack_remaining_{0U};
    std::size_t decay_remaining_{0U};
    std::size_t release_remaining_{0U};
};

} // namespace granular::core
