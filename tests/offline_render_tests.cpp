#include "granular/engine/four_layer_audio_engine.hpp"
#include "gs/test/RtGuard.h"
#include <array>
#include <cmath>
#include <iostream>
#include <optional>
#include <span>

namespace {
using namespace granular::core;
int fail(const char* message) { std::cerr << message << '\n'; return 1; }
bool near(float a, float b, float tolerance = 1.0e-6F) noexcept {
    return std::abs(a - b) <= tolerance;
}

template <std::size_t Frames>
struct BlockFixture {
    std::array<std::array<float, Frames>, 2> main{};
    std::array<std::array<std::array<float, Frames>, 2>, kLayerCount> layers{};

    std::optional<ProcessBlockView> make_block() {
        constexpr Generation generation{91U};
        const auto count = FrameCount{Frames};
        const auto main_bus = AudioBusView::create(
            {std::span<float>{main[0]}, std::span<float>{main[1]}}, 2U, count);
        const auto empty_input = ConstAudioBusView::create({}, 0U, count);
        const auto capacity = RenderCapacity::create(FrameCount{5U}, generation);
        const auto rate = SampleRate::from_hz(48000.0);
        if (!main_bus || !empty_input || !capacity || !rate)
            return std::nullopt;
        std::array<AudioBusView, kLayerCount> output_buses{
            *main_bus, *main_bus, *main_bus, *main_bus};
        std::array<ConstAudioBusView, kLayerCount> layer_inputs{
            *empty_input, *empty_input, *empty_input, *empty_input};
        for (std::size_t layer = 0U; layer < kLayerCount; ++layer) {
            const auto bus = AudioBusView::create(
                {std::span<float>{layers[layer][0]}, std::span<float>{layers[layer][1]}},
                2U, count);
            if (!bus) return std::nullopt;
            output_buses[layer] = *bus;
        }
        return ProcessBlockView::create(
            *main_bus, output_buses, std::span<const ConstAudioBusView>{},
            layer_inputs, count, *rate, *capacity, generation, nullptr);
    }
};

int test_variable_block_offline_render() {
    const std::array<float, 5> pcm{0, 1, 2, 3, 4};
    const auto sample = SampleBufferView::create(
        {std::span<const float>{pcm}, std::span<const float>{}}, 1U, FrameCount{pcm.size()});
    if (!sample) return fail("offline render sample fixture failed");
    auto cursor = SamplerPlaybackCursor::create(*sample, 0U, pcm.size(), 0.0, 1.0);
    if (!cursor) return fail("offline render cursor fixture failed");

    std::array<std::array<float, 5>, kLayerCount> scratch_left{};
    std::array<std::array<float, 5>, kLayerCount> scratch_right{};
    std::array<LayerRenderScratch, kLayerCount> scratch{};
    for (std::size_t layer = 0U; layer < kLayerCount; ++layer) {
        scratch[layer] = {
            std::span<float>{scratch_left[layer]},
            std::span<float>{scratch_right[layer]}};
    }
    const std::array<LayerEngine, kLayerCount> layers{
        LayerEngine::sampler(*cursor), LayerEngine::silent(),
        LayerEngine::silent(), LayerEngine::silent()};
    auto engine = FourLayerAudioEngine::create(layers, scratch);
    if (!engine) return fail("offline render engine creation failed");

    BlockFixture<2U> first;
    BlockFixture<3U> second;
    auto first_block = first.make_block();
    auto second_block = second.make_block();
    if (!first_block || !second_block)
        return fail("variable-size offline process blocks failed");

    if (process_audio_block(*engine, *first_block) != AudioProcessResult::Processed
        || process_audio_block(*engine, *second_block) != AudioProcessResult::Processed)
        return fail("variable-size offline block processing failed");

    const std::array<float, 5> rendered{
        first.main[0][0], first.main[0][1],
        second.main[0][0], second.main[0][1], second.main[0][2]};
    for (std::size_t frame = 0U; frame < rendered.size(); ++frame) {
        if (!near(rendered[frame], static_cast<float>(frame)))
            return fail("offline render golden output changed across block boundary");
    }
    for (std::size_t frame = 0U; frame < 2U; ++frame) {
        if (!near(first.main[0][frame], first.main[1][frame]))
            return fail("offline mono sample was not centered in stereo output");
    }
    for (std::size_t frame = 0U; frame < 3U; ++frame) {
        if (!near(second.main[0][frame], second.main[1][frame]))
            return fail("offline stereo master output diverged between channels");
    }
    return 0;
}

int test_deterministic_granular_offline_golden() {
    const std::array<float, 5> pcm{1, 2, 3, 4, 5};
    const std::array<float, 3> window{1, 1, 1};
    std::array<GrainState, 2> grain_storage{};
    const auto sample = SampleBufferView::create(
        {std::span<const float>{pcm}, std::span<const float>{}}, 1U, FrameCount{pcm.size()});
    if (!sample) return fail("granular offline sample fixture failed");

    auto prepared_voice = GranularVoice::create(
        *sample, grain_storage, window, 0U, pcm.size(), 3U, 2U, 0.0, 1.0, 1.0);
    if (!prepared_voice) return fail("granular offline voice preparation failed");
    std::array<GranularVoice, 1> voices{*prepared_voice};
    auto granular_layer = GranularLayer::create(voices);
    const auto envelope = EnvelopeParameters::create(0U, 0U, 1.0F, 0U);
    if (!granular_layer || !envelope || !granular_layer->note_on(60U, *envelope, 1.0))
        return fail("granular offline layer activation failed");

    std::array<std::array<float, 5>, kLayerCount> scratch_left{};
    std::array<std::array<float, 5>, kLayerCount> scratch_right{};
    std::array<LayerRenderScratch, kLayerCount> scratch{};
    for (std::size_t layer = 0U; layer < kLayerCount; ++layer) {
        scratch[layer] = {
            std::span<float>{scratch_left[layer]},
            std::span<float>{scratch_right[layer]}};
    }
    const std::array<LayerEngine, kLayerCount> layers{
        LayerEngine::granular_layer(*granular_layer), LayerEngine::silent(),
        LayerEngine::silent(), LayerEngine::silent()};
    auto engine = FourLayerAudioEngine::create(layers, scratch);
    if (!engine) return fail("granular offline engine creation failed");

    BlockFixture<2U> first;
    BlockFixture<3U> second;
    auto first_block = first.make_block();
    auto second_block = second.make_block();
    if (!first_block || !second_block)
        return fail("granular offline blocks failed");
    if (process_audio_block(*engine, *first_block) != AudioProcessResult::Processed
        || process_audio_block(*engine, *second_block) != AudioProcessResult::Processed)
        return fail("granular offline block processing failed");

    const std::array<float, 5> rendered{
        first.main[0][0], first.main[0][1],
        second.main[0][0], second.main[0][1], second.main[0][2]};
    const std::array<float, 5> expected{1.0F, 2.0F, 5.0F, 3.0F, 7.0F};
    for (std::size_t frame = 0U; frame < expected.size(); ++frame) {
        if (!near(rendered[frame], expected[frame]))
            return fail("deterministic granular golden output changed");
        const float right = frame < 2U
            ? (frame == 0U ? first.main[1][0] : first.main[1][1])
            : (frame == 2U ? second.main[1][0]
                : (frame == 3U ? second.main[1][1] : second.main[1][2]));
        if (!near(right, expected[frame]))
            return fail("granular offline output is not deterministic stereo mono-centering");
    }
    return 0;
}


int test_repeated_four_layer_lifecycle_golden() {
    const std::array<float, 5> pcm{1, 2, 3, 4, 5};
    const std::array<float, 3> window{1, 1, 1};
    std::array<GrainState, 2> grains{};
    const auto sample = SampleBufferView::create(
        {std::span<const float>{pcm}, std::span<const float>{}}, 1U, FrameCount{pcm.size()});
    if (!sample) return fail("four-layer lifecycle sample fixture failed");

    std::array<SamplerVoice, 1> sampler_voices{};
    auto sampler_layer = SamplerLayer::create(sampler_voices);
    auto prepared_granular = GranularVoice::create(
        *sample, grains, window, 0U, pcm.size(), 3U, 2U, 0.0, 1.0, 1.0);
    if (!sampler_layer || !prepared_granular)
        return fail("four-layer lifecycle preparation failed");
    std::array<GranularVoice, 1> granular_voices{*prepared_granular};
    auto granular_layer = GranularLayer::create(granular_voices);
    const auto envelope = EnvelopeParameters::create(0U, 0U, 1.0F, 0U);
    if (!granular_layer || !envelope)
        return fail("four-layer lifecycle layer preparation failed");

    std::array<std::array<float, 5>, kLayerCount> scratch_left{};
    std::array<std::array<float, 5>, kLayerCount> scratch_right{};
    std::array<LayerRenderScratch, kLayerCount> scratch{};
    for (std::size_t layer = 0U; layer < kLayerCount; ++layer) {
        scratch[layer] = {
            std::span<float>{scratch_left[layer]},
            std::span<float>{scratch_right[layer]}};
    }
    const std::array<LayerEngine, kLayerCount> layers{
        LayerEngine::sampler_layer(*sampler_layer),
        LayerEngine::granular_layer(*granular_layer),
        LayerEngine::silent(), LayerEngine::silent()};
    auto engine = FourLayerAudioEngine::create(layers, scratch);
    if (!engine) return fail("four-layer lifecycle engine creation failed");

    constexpr std::size_t iterations = 1024U;
    std::array<float, 5> golden_left{};
    std::array<float, 5> golden_right{};
    for (std::size_t iteration = 0U; iteration < iterations; ++iteration) {
        sampler_layer->reset();
        granular_layer->reset();
        const auto cursor = SamplerPlaybackCursor::create(
            *sample, 0U, pcm.size(), 0.0, 1.0);
        if (!cursor || !sampler_layer->note_on(60U, *cursor, *envelope)
            || !granular_layer->note_on(61U, *envelope, 1.0))
            return fail("four-layer lifecycle note activation failed");

        BlockFixture<2U> first;
        BlockFixture<3U> second;
        auto first_block = first.make_block();
        auto second_block = second.make_block();
        if (!first_block || !second_block)
            return fail("four-layer lifecycle block preparation failed");

        AudioProcessResult first_result{};
        AudioProcessResult second_result{};
        gs::test::resetRealtimeViolations();
        {
            gs::test::RealtimeSectionGuard guard;
            first_result = process_audio_block(*engine, *first_block);
            second_result = process_audio_block(*engine, *second_block);
        }
        if (first_result != AudioProcessResult::Processed
            || second_result != AudioProcessResult::Processed)
            return fail("four-layer lifecycle render failed");
        if (gs::test::realtimeViolationCount() != 0U)
            return fail("four-layer render triggered selected allocation/deallocation guard");
        if (sampler_layer->active_voice_count() > sampler_voices.size()
            || granular_layer->active_voice_count() > granular_voices.size()
            || granular_voices[0].active_grain_count() > grains.size())
            return fail("four-layer lifecycle exceeded caller-owned storage");

        const std::array<float, 5> rendered_left{
            first.main[0][0], first.main[0][1],
            second.main[0][0], second.main[0][1], second.main[0][2]};
        const std::array<float, 5> rendered_right{
            first.main[1][0], first.main[1][1],
            second.main[1][0], second.main[1][1], second.main[1][2]};
        if (iteration == 0U) {
            golden_left = rendered_left;
            golden_right = rendered_right;
        } else {
            for (std::size_t frame = 0U; frame < rendered_left.size(); ++frame) {
                if (!near(rendered_left[frame], golden_left[frame])
                    || !near(rendered_right[frame], golden_right[frame]))
                    return fail("four-layer lifecycle golden output was not repeatable");
            }
        }
        sampler_layer->note_off(60U);
        granular_layer->note_off(61U);
    }
    sampler_layer->reset();
    granular_layer->reset();
    if (sampler_layer->active_voice_count() != 0U
        || granular_layer->active_voice_count() != 0U
        || granular_voices[0].active_grain_count() != 0U)
        return fail("four-layer lifecycle final reset did not clear runtime state");
    return 0;
}


int test_four_layer_note_off_release_completion() {
    const std::array<float, 4> pcm{1, 1, 1, 1};
    const std::array<float, 3> window{1, 1, 1};
    const auto sample = SampleBufferView::create(
        {std::span<const float>{pcm}, std::span<const float>{}}, 1U, FrameCount{pcm.size()});
    const auto envelope = EnvelopeParameters::create(0U, 0U, 1.0F, 2U);
    if (!sample || !envelope)
        return fail("four-layer release fixtures failed");

    auto cursor = SamplerPlaybackCursor::create(*sample, 0U, pcm.size(), 0.0, 1.0);
    std::array<SamplerVoice, 1> sampler_voices{};
    auto sampler_layer = SamplerLayer::create(sampler_voices);
    std::array<GrainState, 8> grains{};
    auto prepared_granular = GranularVoice::create(
        *sample, grains, window, 0U, pcm.size(), 8U, 1U, 0.0, 0.0, 0.0);
    if (!cursor || !sampler_layer || !prepared_granular)
        return fail("four-layer release voice preparation failed");
    std::array<GranularVoice, 1> granular_voices{*prepared_granular};
    auto granular_layer = GranularLayer::create(granular_voices);
    if (!granular_layer
        || !sampler_layer->note_on(60U, *cursor, *envelope)
        || !granular_layer->note_on(61U, *envelope, 1.0))
        return fail("four-layer release note-on failed");

    std::array<std::array<float, 5>, kLayerCount> scratch_left{};
    std::array<std::array<float, 5>, kLayerCount> scratch_right{};
    std::array<LayerRenderScratch, kLayerCount> scratch{};
    for (std::size_t layer = 0U; layer < kLayerCount; ++layer) {
        scratch[layer] = {
            std::span<float>{scratch_left[layer]},
            std::span<float>{scratch_right[layer]}};
    }
    const std::array<LayerEngine, kLayerCount> layers{
        LayerEngine::sampler_layer(*sampler_layer),
        LayerEngine::granular_layer(*granular_layer),
        LayerEngine::silent(), LayerEngine::silent()};
    auto engine = FourLayerAudioEngine::create(layers, scratch);
    if (!engine) return fail("four-layer release engine creation failed");

    BlockFixture<2U> attack_block;
    auto attack = attack_block.make_block();
    if (!attack) return fail("four-layer pre-release block creation failed");
    AudioProcessResult attack_result{};
    gs::test::resetRealtimeViolations();
    {
        gs::test::RealtimeSectionGuard guard;
        attack_result = process_audio_block(*engine, *attack);
    }
    if (attack_result != AudioProcessResult::Processed)
        return fail("four-layer pre-release render failed");
    if (gs::test::realtimeViolationCount() != 0U)
        return fail("four-layer pre-release render allocated or deallocated");

    if (!near(attack_block.main[0][0], 2.0F)
        || !near(attack_block.main[0][1], 3.0F))
        return fail("four-layer pre-release golden output mismatch");

    sampler_layer->note_off(60U);
    granular_layer->note_off(61U);
    BlockFixture<2U> release_block;
    auto release = release_block.make_block();
    if (!release) return fail("four-layer release block creation failed");
    AudioProcessResult release_result{};
    gs::test::resetRealtimeViolations();
    {
        gs::test::RealtimeSectionGuard guard;
        release_result = process_audio_block(*engine, *release);
    }
    if (release_result != AudioProcessResult::Processed)
        return fail("four-layer release render failed");
    if (gs::test::realtimeViolationCount() != 0U)
        return fail("four-layer release render allocated or deallocated");

    if (!near(release_block.main[0][0], 1.5F)
        || !near(release_block.main[0][1], 0.0F)
        || !near(release_block.main[1][0], 1.5F)
        || !near(release_block.main[1][1], 0.0F))
        return fail("four-layer ADSR release golden output mismatch");
    if (sampler_layer->active_voice_count() != 0U
        || granular_layer->active_voice_count() != 0U
        || granular_voices[0].active_grain_count() != 0U)
        return fail("four-layer voices or grains were not retired after release");
    return 0;
}

} // namespace

int main() {
    if (test_variable_block_offline_render() != 0
        || test_deterministic_granular_offline_golden() != 0
        || test_repeated_four_layer_lifecycle_golden() != 0
        || test_four_layer_note_off_release_completion() != 0)
        return 1;
    std::cout << "Offline render tests passed\n";
    return 0;
}
