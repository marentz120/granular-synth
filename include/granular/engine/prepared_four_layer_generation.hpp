#pragma once

#include "granular/core/prepared_sample_generation.hpp"
#include "granular/core/runtime_activation_coordinator.hpp"
#include "granular/engine/four_layer_audio_engine.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <span>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

namespace granular::core
{

// Preparation input for one Sampler layer. Ownership of asset transfers to prepare().
struct SamplerLayerPreparation final
{
    std::unique_ptr<PreparedSampleAsset> asset;
    std::size_t voice_capacity{0U};
};

// Preparation input for one Granular layer. All capacities and DSP parameters are
// caller supplied; this type introduces no product-wide resource or musical policy.
struct GranularLayerPreparation final
{
    std::unique_ptr<PreparedSampleAsset> asset;
    std::size_t voice_capacity{0U};
    std::size_t grains_per_voice{0U};
    std::vector<float> window;
    std::size_t grain_size_frames{0U};
    std::size_t spawn_interval_frames{0U};
    double initial_scan_position{0.0};
    double scan_increment{0.0};
    double default_playback_increment{1.0};
};

using PreparedLayerPreparation =
    std::variant<SamplerLayerPreparation, GranularLayerPreparation>;

struct PreparedSamplerLayerRuntimeState final
{
    explicit PreparedSamplerLayerRuntimeState(SampleBufferView borrowed_sample) noexcept
        : sample{borrowed_sample} {}

    PreparedSamplerLayerRuntimeState(const PreparedSamplerLayerRuntimeState&) = delete;
    PreparedSamplerLayerRuntimeState& operator=(const PreparedSamplerLayerRuntimeState&) = delete;
    PreparedSamplerLayerRuntimeState(PreparedSamplerLayerRuntimeState&&) = delete;
    PreparedSamplerLayerRuntimeState& operator=(PreparedSamplerLayerRuntimeState&&) = delete;

    SampleBufferView sample;
    std::vector<SamplerVoice> voices;
    std::optional<SamplerLayer> layer;

    bool prepare(std::size_t voice_capacity)
    {
        if (voice_capacity == 0U)
            return false;
        voices.resize(voice_capacity);
        auto prepared_layer = SamplerLayer::create(voices);
        if (!prepared_layer)
            return false;
        layer.emplace(std::move(*prepared_layer));
        return true;
    }
};

struct PreparedGranularLayerRuntimeState final
{
    explicit PreparedGranularLayerRuntimeState(SampleBufferView borrowed_sample) noexcept
        : sample{borrowed_sample} {}

    PreparedGranularLayerRuntimeState(const PreparedGranularLayerRuntimeState&) = delete;
    PreparedGranularLayerRuntimeState& operator=(const PreparedGranularLayerRuntimeState&) = delete;
    PreparedGranularLayerRuntimeState(PreparedGranularLayerRuntimeState&&) = delete;
    PreparedGranularLayerRuntimeState& operator=(PreparedGranularLayerRuntimeState&&) = delete;

    SampleBufferView sample;
    std::vector<float> window;
    std::vector<std::vector<GrainState>> grain_storage;
    std::vector<GranularVoice> voices;
    std::optional<GranularLayer> layer;

    bool prepare(const GranularLayerPreparation& preparation)
    {
        if (preparation.voice_capacity == 0U
            || preparation.grains_per_voice == 0U
            || preparation.window.empty()
            || preparation.grain_size_frames == 0U
            || preparation.spawn_interval_frames == 0U)
            return false;

        window = preparation.window;
        grain_storage.reserve(preparation.voice_capacity);
        voices.reserve(preparation.voice_capacity);

        for (std::size_t index = 0U; index < preparation.voice_capacity; ++index)
        {
            grain_storage.emplace_back(preparation.grains_per_voice);
            auto voice = GranularVoice::create(
                sample, grain_storage.back(), window, 0U, sample.frames().value,
                preparation.grain_size_frames, preparation.spawn_interval_frames,
                preparation.initial_scan_position, preparation.scan_increment,
                preparation.default_playback_increment);
            if (!voice)
                return false;
            voices.emplace_back(std::move(*voice));
        }

        auto prepared_layer = GranularLayer::create(voices);
        if (!prepared_layer)
            return false;
        layer.emplace(std::move(*prepared_layer));
        return true;
    }
};

// The only activation handle for a complete four-layer generation.
// Layer runtime objects and scratch buffers are fixed in place before the mixer binds
// its borrowed pointers/spans. The handle must never move after construction.
class PreparedFourLayerGeneration final
{
public:
    static constexpr std::size_t kLayerCount = granular::core::kLayerCount;

    using SamplerGeneration = PreparedSampleGeneration<PreparedSamplerLayerRuntimeState>;
    using GranularGeneration = PreparedSampleGeneration<PreparedGranularLayerRuntimeState>;
    using LayerOwner = std::variant<
        std::unique_ptr<SamplerGeneration>,
        std::unique_ptr<GranularGeneration>>;

    PreparedFourLayerGeneration(const PreparedFourLayerGeneration&) = delete;
    PreparedFourLayerGeneration& operator=(const PreparedFourLayerGeneration&) = delete;
    PreparedFourLayerGeneration(PreparedFourLayerGeneration&&) = delete;
    PreparedFourLayerGeneration& operator=(PreparedFourLayerGeneration&&) = delete;

    // The complete candidate is built before it can be published. On any invalid
    // layer or allocation/preparation exception, all partial ownership is reclaimed
    // in normal context and no candidate is returned.
    [[nodiscard]] static std::unique_ptr<PreparedFourLayerGeneration> prepare(
        std::array<PreparedLayerPreparation, kLayerCount> preparations,
        std::size_t render_capacity)
    {
        if (render_capacity == 0U)
            return {};

        try
        {
            auto generation = std::unique_ptr<PreparedFourLayerGeneration>(
                new PreparedFourLayerGeneration{});

            for (std::size_t index = 0U; index < kLayerCount; ++index)
            {
                if (auto* sampler = std::get_if<SamplerLayerPreparation>(&preparations[index]))
                {
                    auto prepared = prepare_sampler(std::move(*sampler));
                    if (!prepared)
                        return {};
                    generation->layers_[index] = std::move(prepared);
                }
                else
                {
                    auto& granular = std::get<GranularLayerPreparation>(preparations[index]);
                    auto prepared = prepare_granular(std::move(granular));
                    if (!prepared)
                        return {};
                    generation->layers_[index] = std::move(prepared);
                }
            }

            std::array<LayerEngine, kLayerCount> engines{
                LayerEngine::silent(), LayerEngine::silent(),
                LayerEngine::silent(), LayerEngine::silent()};
            for (std::size_t index = 0U; index < kLayerCount; ++index)
            {
                if (auto* sampler = std::get_if<std::unique_ptr<SamplerGeneration>>(
                        &generation->layers_[index]))
                {
                    if (!*sampler || !(*sampler)->runtime_state().layer)
                        return {};
                    engines[index] = LayerEngine::sampler_layer(
                        *(*sampler)->runtime_state().layer);
                }
                else
                {
                    auto* granular = std::get_if<std::unique_ptr<GranularGeneration>>(
                        &generation->layers_[index]);
                    if (granular == nullptr || !*granular
                        || !(*granular)->runtime_state().layer)
                        return {};
                    engines[index] = LayerEngine::granular_layer(
                        *(*granular)->runtime_state().layer);
                }
            }

            std::array<LayerRenderScratch, kLayerCount> scratch_views{};
            for (std::size_t index = 0U; index < kLayerCount; ++index)
            {
                auto& left = generation->scratch_storage_[index * 2U];
                auto& right = generation->scratch_storage_[index * 2U + 1U];
                left.resize(render_capacity);
                right.resize(render_capacity);
                scratch_views[index] = {
                    std::span<float>{left}, std::span<float>{right}};
            }

            auto engine = FourLayerAudioEngine::create(engines, scratch_views);
            if (!engine)
                return {};
            generation->engine_.emplace(std::move(*engine));
            return generation;
        }
        catch (...)
        {
            return {};
        }
    }

    [[nodiscard]] bool sampler_note_on(
        std::size_t layer_index,
        std::uint8_t note,
        double start_position,
        double playback_increment,
        EnvelopeParameters envelope,
        bool loop_release_enabled = false) noexcept
    {
        if (layer_index >= kLayerCount)
            return false;
        auto* owner = std::get_if<std::unique_ptr<SamplerGeneration>>(
            &layers_[layer_index]);
        if (owner == nullptr || !*owner)
            return false;
        auto& state = (*owner)->runtime_state();
        auto cursor = SamplerPlaybackCursor::create(
            state.sample, 0U, state.sample.frames().value,
            start_position, playback_increment);
        return cursor && state.layer->note_on(
            note, std::move(*cursor), envelope, loop_release_enabled);
    }

    [[nodiscard]] bool granular_note_on(
        std::size_t layer_index,
        std::uint8_t note,
        EnvelopeParameters envelope,
        double playback_increment) noexcept
    {
        if (layer_index >= kLayerCount)
            return false;
        auto* owner = std::get_if<std::unique_ptr<GranularGeneration>>(
            &layers_[layer_index]);
        return owner != nullptr && *owner
            && (*owner)->runtime_state().layer->note_on(
                note, envelope, playback_increment);
    }

    void note_off(std::size_t layer_index, std::uint8_t note) noexcept
    {
        if (layer_index >= kLayerCount)
            return;
        if (auto* sampler = std::get_if<std::unique_ptr<SamplerGeneration>>(
                &layers_[layer_index]))
        {
            if (*sampler)
                (*sampler)->runtime_state().layer->note_off(note);
            return;
        }
        if (auto* granular = std::get_if<std::unique_ptr<GranularGeneration>>(
                &layers_[layer_index]))
        {
            if (*granular)
                (*granular)->runtime_state().layer->note_off(note);
        }
    }

    [[nodiscard]] bool process(ProcessBlockView& block) noexcept
    {
        return engine_ && engine_->process(block);
    }

    [[nodiscard]] bool operator()(ProcessBlockView& block) noexcept
    {
        return process(block);
    }

private:
    PreparedFourLayerGeneration() = default;

    [[nodiscard]] static std::unique_ptr<SamplerGeneration> prepare_sampler(
        SamplerLayerPreparation preparation)
    {
        if (!preparation.asset)
            return {};
        return SamplerGeneration::prepare(
            std::move(preparation.asset),
            [&preparation](const SampleBufferView& sample,
                           std::optional<PreparedSamplerLayerRuntimeState>& slot) {
                auto& state = slot.emplace(sample);
                return state.prepare(preparation.voice_capacity);
            });
    }

    [[nodiscard]] static std::unique_ptr<GranularGeneration> prepare_granular(
        GranularLayerPreparation preparation)
    {
        if (!preparation.asset)
            return {};
        return GranularGeneration::prepare(
            std::move(preparation.asset),
            [&preparation](const SampleBufferView& sample,
                           std::optional<PreparedGranularLayerRuntimeState>& slot) {
                auto& state = slot.emplace(sample);
                return state.prepare(preparation);
            });
    }

    // Declaration order is intentional: engine descriptors are destroyed first,
    // then scratch storage, then the layer owners they reference.
    std::array<LayerOwner, kLayerCount> layers_{};
    std::array<std::vector<float>, kLayerCount * 2U> scratch_storage_{};
    std::optional<FourLayerAudioEngine> engine_{};
};

} // namespace granular::core
