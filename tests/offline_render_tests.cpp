#include "granular/engine/four_layer_audio_engine.hpp"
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

} // namespace

int main() {
    if (test_variable_block_offline_render() != 0)
        return 1;
    std::cout << "Offline render tests passed\n";
    return 0;
}
