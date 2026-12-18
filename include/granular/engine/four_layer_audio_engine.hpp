#pragma once
#include "granular/core/audio_process_contract.hpp"
#include "granular/engine/granular_voice.hpp"
#include "granular/engine/granular_layer.hpp"
#include "granular/engine/sampler_playback_cursor.hpp"
#include "granular/engine/sampler_layer.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>

namespace granular::core {

enum class LayerEngineKind { Silent, Sampler, SamplerLayer, Granular, GranularLayer };

// Non-owning selector for one already-prepared engine voice.
class LayerEngine final {
public:
    [[nodiscard]] static constexpr LayerEngine silent() noexcept { return LayerEngine{}; }

    [[nodiscard]] static LayerEngine sampler(SamplerPlaybackCursor& cursor) noexcept {
        return LayerEngine{LayerEngineKind::Sampler, &cursor, nullptr};
    }

    [[nodiscard]] static LayerEngine sampler_layer(SamplerLayer& layer) noexcept {
        return LayerEngine{LayerEngineKind::SamplerLayer, nullptr, nullptr, &layer};
    }

    [[nodiscard]] static LayerEngine granular_layer(GranularLayer& layer) noexcept {
        return LayerEngine{LayerEngineKind::GranularLayer, nullptr, nullptr, nullptr, &layer};
    }

    [[nodiscard]] static LayerEngine granular(GranularVoice& voice) noexcept {
        return LayerEngine{LayerEngineKind::Granular, nullptr, &voice};
    }

private:
    friend class FourLayerAudioEngine;
    constexpr LayerEngine() noexcept = default;
    constexpr LayerEngine(
        LayerEngineKind kind, SamplerPlaybackCursor* sampler, GranularVoice* granular,
        SamplerLayer* sampler_layer = nullptr, GranularLayer* granular_layer = nullptr) noexcept
        : kind_{kind}, sampler_{sampler}, granular_{granular},
          sampler_layer_{sampler_layer}, granular_layer_{granular_layer} {}

    LayerEngineKind kind_{LayerEngineKind::Silent};
    SamplerPlaybackCursor* sampler_{nullptr};
    GranularVoice* granular_{nullptr};
    SamplerLayer* sampler_layer_{nullptr};
    GranularLayer* granular_layer_{nullptr};
};

struct LayerRenderScratch final {
    std::span<float> left;
    std::span<float> right;
};

// Four-layer, headless engine mixer. Layer engines and scratch buffers are caller-owned.
// Scratch/output storage must remain valid and disjoint for the duration of render.
class FourLayerAudioEngine final {
public:
    [[nodiscard]] static std::optional<FourLayerAudioEngine> create(
        std::array<LayerEngine, kLayerCount> layers,
        std::array<LayerRenderScratch, kLayerCount> scratch) noexcept
    {
        for (const auto& layer : layers) {
            if ((layer.kind_ == LayerEngineKind::Sampler && layer.sampler_ == nullptr)
                || (layer.kind_ == LayerEngineKind::SamplerLayer && layer.sampler_layer_ == nullptr)
                || (layer.kind_ == LayerEngineKind::Granular && layer.granular_ == nullptr)
                || (layer.kind_ == LayerEngineKind::GranularLayer && layer.granular_layer_ == nullptr))
                return std::nullopt;
        }
        return FourLayerAudioEngine{layers, scratch};
    }

    [[nodiscard]] bool operator()(ProcessBlockView& block) noexcept {
        return process(block);
    }

    [[nodiscard]] bool process(ProcessBlockView& block) noexcept {
        const std::size_t frames = block.frames().value;
        std::array<std::span<float>, 18U> ranges{};
        std::size_t range_count = 0U;

        const auto append_range = [&ranges, &range_count](std::span<float> range) noexcept {
            if (!range.empty() && range_count < ranges.size())
                ranges[range_count++] = range;
        };

        // Validate caller-prepared scratch capacity and collect its active extents.
        std::array<LayerRenderScratch, kLayerCount> active_scratch{};
        for (std::size_t layer = 0U; layer < kLayerCount; ++layer) {
            if (scratch_[layer].left.size() < frames
                || scratch_[layer].right.size() < frames)
                return false;
            active_scratch[layer] = {
                scratch_[layer].left.first(frames),
                scratch_[layer].right.first(frames)};
            append_range(active_scratch[layer].left);
            append_range(active_scratch[layer].right);
        }

        // Collect all active output channels. Reject aliasing rather than relying on
        // undocumented in-place semantics between master, layer and scratch buffers.
        const auto append_bus = [&append_range](AudioBusView bus) noexcept {
            for (std::size_t channel = 0U; channel < bus.channel_count(); ++channel)
                append_range(bus.channel(channel));
        };
        append_bus(block.main_output());
        for (const auto& bus : block.layer_outputs())
            append_bus(bus);

        for (std::size_t left = 0U; left < range_count; ++left) {
            for (std::size_t right = left + 1U; right < range_count; ++right) {
                if (overlaps(ranges[left], ranges[right]))
                    return false;
            }
        }

        // Render each layer into its own preallocated stereo scratch buffer.
        for (std::size_t layer = 0U; layer < kLayerCount; ++layer) {
            auto left = active_scratch[layer].left;
            auto right = active_scratch[layer].right;
            std::fill(left.begin(), left.end(), 0.0F);
            std::fill(right.begin(), right.end(), 0.0F);

            auto& engine = layers_[layer];
            if (engine.kind_ == LayerEngineKind::Sampler) {
                for (std::size_t frame = 0U; frame < frames; ++frame) {
                    float sample_left = 0.0F;
                    float sample_right = 0.0F;
                    (void)engine.sampler_->next_frame(sample_left, sample_right);
                    left[frame] = sample_left;
                    right[frame] = sample_right;
                }
            } else if (engine.kind_ == LayerEngineKind::SamplerLayer) {
                if (!engine.sampler_layer_->render_add(left, right))
                    return false;
            } else if (engine.kind_ == LayerEngineKind::Granular) {
                if (!engine.granular_->render_add(left, right))
                    return false;
            } else if (engine.kind_ == LayerEngineKind::GranularLayer) {
                if (!engine.granular_layer_->render_add(left, right))
                    return false;
            }
        }

        // Publish individual layer buses from scratch.
        const auto& layer_outputs = block.layer_outputs();
        for (std::size_t layer = 0U; layer < kLayerCount; ++layer) {
            const auto bus = layer_outputs[layer];
            if (bus.channel_count() == 1U) {
                auto output = bus.channel(0U);
                const auto left = active_scratch[layer].left;
                const auto right = active_scratch[layer].right;
                for (std::size_t frame = 0U; frame < frames; ++frame)
                    output[frame] = 0.5F * (left[frame] + right[frame]);
            } else if (bus.channel_count() == 2U) {
                const auto left_output = bus.channel(0U);
                const auto right_output = bus.channel(1U);
                const auto left = active_scratch[layer].left;
                const auto right = active_scratch[layer].right;
                std::copy(left.begin(), left.end(), left_output.begin());
                std::copy(right.begin(), right.end(), right_output.begin());
            }
        }

        // Sum the four independent layer scratch buffers into the main output.
        const auto main = block.main_output();
        if (main.channel_count() == 1U) {
            auto output = main.channel(0U);
            for (std::size_t frame = 0U; frame < frames; ++frame) {
                float left_sum = 0.0F;
                float right_sum = 0.0F;
                for (std::size_t layer = 0U; layer < kLayerCount; ++layer) {
                    left_sum += active_scratch[layer].left[frame];
                    right_sum += active_scratch[layer].right[frame];
                }
                output[frame] = 0.5F * (left_sum + right_sum);
            }
        } else if (main.channel_count() == 2U) {
            auto output_left = main.channel(0U);
            auto output_right = main.channel(1U);
            for (std::size_t frame = 0U; frame < frames; ++frame) {
                float left_sum = 0.0F;
                float right_sum = 0.0F;
                for (std::size_t layer = 0U; layer < kLayerCount; ++layer) {
                    left_sum += active_scratch[layer].left[frame];
                    right_sum += active_scratch[layer].right[frame];
                }
                output_left[frame] = left_sum;
                output_right[frame] = right_sum;
            }
        }
        return true;
    }

private:
    FourLayerAudioEngine(
        std::array<LayerEngine, kLayerCount> layers,
        std::array<LayerRenderScratch, kLayerCount> scratch) noexcept
        : layers_{layers}, scratch_{scratch} {}

    [[nodiscard]] static bool overlaps(
        std::span<float> left, std::span<float> right) noexcept
    {
        if (left.empty() || right.empty())
            return false;
        const auto left_begin = reinterpret_cast<std::uintptr_t>(left.data());
        const auto right_begin = reinterpret_cast<std::uintptr_t>(right.data());
        const auto left_bytes = left.size_bytes();
        const auto right_bytes = right.size_bytes();
        const auto max_value = std::numeric_limits<std::uintptr_t>::max();
        if (left_bytes > max_value - left_begin || right_bytes > max_value - right_begin)
            return true;
        const auto left_end = left_begin + left_bytes;
        const auto right_end = right_begin + right_bytes;
        return left_begin < right_end && right_begin < left_end;
    }

    std::array<LayerEngine, kLayerCount> layers_{};
    std::array<LayerRenderScratch, kLayerCount> scratch_{};
};

} // namespace granular::core
