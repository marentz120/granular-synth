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
bool near(float a, float b, float tolerance = 1.0e-5F) noexcept {
    return std::abs(a - b) <= tolerance;
}

template <std::size_t Frames>
struct Fixture {
    std::array<std::array<float, Frames>, 2> main{};
    std::array<std::array<std::array<float, Frames>, 2>, kLayerCount> layer{};
    std::array<std::array<std::array<float, Frames>, 2>, kLayerCount> scratch{};

    std::optional<ProcessBlockView> make_block() {
        constexpr FrameCount count{Frames};
        constexpr Generation generation{77U};
        const auto main_bus = AudioBusView::create(
            {std::span<float>{main[0]}, std::span<float>{main[1]}}, 2U, count);
        if (!main_bus) return std::nullopt;
        const auto empty_input = ConstAudioBusView::create({}, 0U, count);
        if (!empty_input) return std::nullopt;
        std::array<AudioBusView, kLayerCount> outputs{
            *main_bus, *main_bus, *main_bus, *main_bus};
        std::array<ConstAudioBusView, kLayerCount> inputs{
            *empty_input, *empty_input, *empty_input, *empty_input};
        for (std::size_t i = 0U; i < kLayerCount; ++i) {
            const auto bus = AudioBusView::create(
                {std::span<float>{layer[i][0]}, std::span<float>{layer[i][1]}}, 2U, count);
            if (!bus) return std::nullopt;
            outputs[i] = *bus;
            inputs[i] = *empty_input;
        }
        const auto rate = SampleRate::from_hz(48000.0);
        const auto capacity = RenderCapacity::create(count, generation);
        if (!rate || !capacity) return std::nullopt;
        return ProcessBlockView::create(
            *main_bus, outputs, std::span<const ConstAudioBusView>{},
            inputs, count, *rate, *capacity, generation, nullptr);
    }

    std::array<LayerRenderScratch, kLayerCount> make_scratch() {
        std::array<LayerRenderScratch, kLayerCount> result{};
        for (std::size_t i = 0U; i < kLayerCount; ++i)
            result[i] = {std::span<float>{scratch[i][0]}, std::span<float>{scratch[i][1]}};
        return result;
    }
};

int test_four_layer_sampler_mix() {
    constexpr std::size_t frames = 4U;
    Fixture<frames> fixture;
    auto block = fixture.make_block();
    if (!block) return fail("process block fixture failed");

    const std::array<float, 4> pcm0{1, 2, 3, 4};
    const std::array<float, 4> pcm1{10, 20, 30, 40};
    const auto sample0 = SampleBufferView::create(
        {std::span<const float>{pcm0}, std::span<const float>{}}, 1U, FrameCount{frames});
    const auto sample1 = SampleBufferView::create(
        {std::span<const float>{pcm1}, std::span<const float>{}}, 1U, FrameCount{frames});
    if (!sample0 || !sample1) return fail("sample view fixture failed");
    auto sampler0 = SamplerPlaybackCursor::create(*sample0, 0U, frames, 0.0, 1.0);
    auto sampler1 = SamplerPlaybackCursor::create(*sample1, 0U, frames, 0.0, 1.0);
    if (!sampler0 || !sampler1) return fail("sampler cursor fixture failed");

    const std::array<LayerEngine, kLayerCount> layers{
        LayerEngine::sampler(*sampler0), LayerEngine::silent(),
        LayerEngine::sampler(*sampler1), LayerEngine::silent()};
    auto engine = FourLayerAudioEngine::create(layers, fixture.make_scratch());
    if (!engine) return fail("four-layer engine creation failed");
    if (process_audio_block(*engine, *block) != AudioProcessResult::Processed) return fail("four-layer render failed");

    for (std::size_t i = 0U; i < frames; ++i) {
        const float a = static_cast<float>(i + 1U);
        const float b = static_cast<float>((i + 1U) * 10U);
        if (!near(fixture.layer[0][0][i], a) || !near(fixture.layer[2][0][i], b)
            || !near(fixture.main[0][i], a + b)
            || !near(fixture.main[1][i], a + b))
            return fail("four-layer routing or main mix was incorrect");
    }
    return 0;
}

int test_granular_layer_and_silent_outputs() {
    constexpr std::size_t frames = 3U;
    Fixture<frames> fixture;
    auto block = fixture.make_block();
    if (!block) return fail("granular process block fixture failed");
    const std::array<float, 5> pcm{1, 2, 3, 4, 5};
    const std::array<float, 3> window{1, 1, 1};
    std::array<GrainState, 2> grain_storage{};
    const auto sample = SampleBufferView::create(
        {std::span<const float>{pcm}, std::span<const float>{}}, 1U, FrameCount{pcm.size()});
    if (!sample) return fail("granular sample fixture failed");
    auto granular = GranularVoice::create(
        *sample, grain_storage, window, 0U, 5U, 3U, 4U, 0.0, 0.0, 1.0);
    if (!granular) return fail("granular voice fixture failed");
    const std::array<LayerEngine, kLayerCount> layers{
        LayerEngine::silent(), LayerEngine::granular(*granular),
        LayerEngine::silent(), LayerEngine::silent()};
    auto engine = FourLayerAudioEngine::create(layers, fixture.make_scratch());
    if (!engine || process_audio_block(*engine, *block) != AudioProcessResult::Processed)
        return fail("granular layer render failed");
    for (std::size_t i = 0U; i < frames; ++i) {
        const float expected = static_cast<float>(i + 1U);
        if (!near(fixture.layer[1][0][i], expected)
            || !near(fixture.main[0][i], expected)
            || !near(fixture.main[1][i], expected))
            return fail("granular layer did not reach its layer and master outputs");
    }
    return 0;
}


int test_polyphonic_sampler_layer_in_engine() {
    constexpr std::size_t frames = 2U;
    Fixture<frames> fixture;
    auto block = fixture.make_block();
    if (!block) return fail("polyphonic sampler block fixture failed");
    const std::array<float, 4> pcm{2, 2, 2, 2};
    const auto sample = SampleBufferView::create(
        {std::span<const float>{pcm}, std::span<const float>{}}, 1U, FrameCount{pcm.size()});
    const auto envelope = EnvelopeParameters::create(0U, 0U, 1.0F, 0U);
    if (!sample || !envelope) return fail("polyphonic sampler fixtures failed");
    auto cursor = SamplerPlaybackCursor::create(*sample, 0U, pcm.size(), 0.0, 1.0);
    if (!cursor) return fail("polyphonic sampler cursor failed");
    std::array<SamplerVoice, 2> voices{};
    auto sampler_layer = SamplerLayer::create(voices);
    if (!sampler_layer || !sampler_layer->note_on(60U, *cursor, *envelope))
        return fail("polyphonic sampler note-on failed");
    const std::array<LayerEngine, kLayerCount> layers{
        LayerEngine::silent(), LayerEngine::sampler_layer(*sampler_layer),
        LayerEngine::silent(), LayerEngine::silent()};
    auto engine = FourLayerAudioEngine::create(layers, fixture.make_scratch());
    if (!engine || process_audio_block(*engine, *block) != AudioProcessResult::Processed)
        return fail("polyphonic sampler layer render failed");
    for (std::size_t i = 0U; i < frames; ++i) {
        if (!near(fixture.layer[1][0][i], 2.0F)
            || !near(fixture.main[0][i], 2.0F)
            || !near(fixture.main[1][i], 2.0F))
            return fail("polyphonic sampler layer did not reach the engine outputs");
    }
    return 0;
}


int test_granular_layer_in_engine() {
    constexpr std::size_t frames = 2U;
    Fixture<frames> fixture;
    auto block = fixture.make_block();
    if (!block) return fail("granular layer engine block fixture failed");
    const std::array<float, 4> pcm{2, 2, 2, 2};
    const std::array<float, 2> window{1, 1};
    const auto sample = SampleBufferView::create(
        {std::span<const float>{pcm}, std::span<const float>{}}, 1U, FrameCount{pcm.size()});
    const auto envelope = EnvelopeParameters::create(0U, 0U, 1.0F, 0U);
    if (!sample || !envelope) return fail("granular layer engine fixtures failed");
    std::array<GrainState, 4> storage{};
    auto voice = GranularVoice::create(*sample, storage, window, 0U, pcm.size(), 4U, 4U, 0, 0, 0);
    if (!voice) return fail("granular layer engine voice preparation failed");
    std::array<GranularVoice, 1> voices{*voice};
    auto granular_layer = GranularLayer::create(voices);
    if (!granular_layer || !granular_layer->note_on(60U, *envelope, 0.0))
        return fail("granular layer engine note-on failed");
    const std::array<LayerEngine, kLayerCount> layers{
        LayerEngine::silent(), LayerEngine::silent(),
        LayerEngine::granular_layer(*granular_layer), LayerEngine::silent()};
    auto engine = FourLayerAudioEngine::create(layers, fixture.make_scratch());
    if (!engine || process_audio_block(*engine, *block) != AudioProcessResult::Processed)
        return fail("granular layer engine process failed");
    for (std::size_t i = 0U; i < frames; ++i) {
        if (!near(fixture.layer[2][0][i], 2.0F)
            || !near(fixture.main[0][i], 2.0F)
            || !near(fixture.main[1][i], 2.0F))
            return fail("granular layer did not route to layer and master outputs");
    }
    return 0;
}

int test_rt_guard_and_alias_rejection() {
    constexpr std::size_t frames = 4U;
    Fixture<frames> fixture;
    auto block = fixture.make_block();
    if (!block) return fail("RT fixture block failed");
    const std::array<LayerEngine, kLayerCount> layers{
        LayerEngine::silent(), LayerEngine::silent(),
        LayerEngine::silent(), LayerEngine::silent()};
    auto engine = FourLayerAudioEngine::create(layers, fixture.make_scratch());
    if (!engine) return fail("silent engine creation failed");
    gs::test::resetRealtimeViolations();
    {
        gs::test::RealtimeSectionGuard guard;
        if (process_audio_block(*engine, *block) != AudioProcessResult::Processed)
            return fail("guarded engine process failed");
    }
    if (gs::test::realtimeViolationCount() != 0U)
        return fail("four-layer render triggered selected allocation/deallocation guard");

    auto alias_scratch = fixture.make_scratch();
    alias_scratch[0].left = std::span<float>{fixture.main[0]};
    auto aliased_engine = FourLayerAudioEngine::create(layers, alias_scratch);
    if (!aliased_engine || aliased_engine->process(*block))
        return fail("overlapping scratch/output buffers were not rejected");
    return 0;
}

} // namespace

int main() {
    if (test_four_layer_sampler_mix() != 0
        || test_granular_layer_and_silent_outputs() != 0
        || test_polyphonic_sampler_layer_in_engine() != 0
        || test_granular_layer_in_engine() != 0
        || test_rt_guard_and_alias_rejection() != 0)
        return 1;
    std::cout << "Four-layer audio engine tests passed\n";
    return 0;
}
