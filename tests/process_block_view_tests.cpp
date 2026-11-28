#include "granular/core/process_block_view.hpp"

#include <array>
#include <cstddef>
#include <iostream>
#include <span>

namespace
{

int fail(const char* message)
{
    std::cerr << message << '\n';
    return 1;
}

} // namespace

int main()
{
    using granular::core::AudioBusView;
    using granular::core::ConstAudioBusView;
    using granular::core::FrameCount;
    using granular::core::kLayerCount;
    using granular::core::ProcessBlockView;
    using granular::core::SampleRate;

    constexpr FrameCount frames{32U};
    std::array<float, 32> main_left{};
    std::array<float, 32> main_right{};
    std::array<float, 32> input_left{};
    std::array<float, 32> input_right{};

    const auto make_output = [&frames](std::array<float, 32>& left,
                                       std::array<float, 32>& right) {
        return AudioBusView::create(
            {std::span<float>{left}, std::span<float>{right}}, 2U, frames);
    };
    const auto make_input = [&frames](std::array<float, 32>& left,
                                      std::array<float, 32>& right) {
        return ConstAudioBusView::create(
            {std::span<const float>{left}, std::span<const float>{right}}, 2U, frames);
    };

    const auto main_output = make_output(main_left, main_right);
    const auto physical_input = make_input(input_left, input_right);
    if (!main_output.has_value() || !physical_input.has_value())
    {
        return fail("test fixture bus construction failed");
    }

    std::array<AudioBusView, kLayerCount> layer_outputs{
        *main_output, *main_output, *main_output, *main_output
    };
    std::array<ConstAudioBusView, kLayerCount> layer_inputs{
        *physical_input, *physical_input, *physical_input, *physical_input
    };
    const std::array<ConstAudioBusView, 1> physical_inputs{*physical_input};

    const auto rate = SampleRate::from_hz(48000.0);
    if (!rate.has_value())
    {
        return fail("test fixture sample rate construction failed");
    }

    const auto block = ProcessBlockView::create(
        *main_output,
        layer_outputs,
        std::span<const ConstAudioBusView>{physical_inputs},
        layer_inputs,
        frames,
        *rate,
        nullptr);

    if (!block.has_value() || block->frames() != frames
        || block->sample_rate().hz() != 48000.0
        || block->input_buses().size() != 1U
        || block->layer_outputs().size() != kLayerCount
        || block->layer_inputs().size() != kLayerCount
        || block->main_output().channel_count() != 2U)
    {
        return fail("valid process block view was rejected or changed");
    }

    const auto short_output = AudioBusView::create(
        {std::span<float>{main_left.data(), 16U}, std::span<float>{main_right.data(), 16U}},
        2U,
        FrameCount{16U});
    if (!short_output.has_value())
    {
        return fail("short output fixture construction failed");
    }

    auto invalid_outputs = layer_outputs;
    invalid_outputs[2] = *short_output;
    if (ProcessBlockView::create(
            *main_output,
            invalid_outputs,
            std::span<const ConstAudioBusView>{physical_inputs},
            layer_inputs,
            frames,
            *rate,
            nullptr).has_value())
    {
        return fail("process block accepted a layer output with mismatched frame count");
    }

    const auto short_input = ConstAudioBusView::create(
        {std::span<const float>{input_left.data(), 16U},
         std::span<const float>{input_right.data(), 16U}},
        2U,
        FrameCount{16U});
    if (!short_input.has_value())
    {
        return fail("short input fixture construction failed");
    }

    const std::array<ConstAudioBusView, 1> invalid_physical_inputs{*short_input};
    if (ProcessBlockView::create(
            *main_output,
            layer_outputs,
            std::span<const ConstAudioBusView>{invalid_physical_inputs},
            layer_inputs,
            frames,
            *rate,
            nullptr).has_value())
    {
        return fail("process block accepted a physical input with mismatched frame count");
    }

    std::cout << "Process block view tests passed\n";
    return 0;
}
