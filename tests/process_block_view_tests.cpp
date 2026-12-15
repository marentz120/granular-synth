#include "granular/core/process_block_view.hpp"

#include <array>
#include <cstddef>
#include <iostream>
#include <optional>
#include <span>

namespace
{

using granular::core::AudioBusView;
using granular::core::ConstAudioBusView;
using granular::core::FrameCount;
using granular::core::Generation;
using granular::core::kLayerCount;
using granular::core::ProcessBlockView;
using granular::core::RenderCapacity;
using granular::core::SampleRate;

int fail(const char* message)
{
    std::cerr << message << '\n';
    return 1;
}

// All arguments for one ProcessBlockView::create call. Each negative test copies an accepted
// baseline and changes exactly one field, so a rejection can only come from that field.
struct BlockArgs
{
    AudioBusView main_output;
    std::array<AudioBusView, kLayerCount> layer_outputs;
    std::span<const ConstAudioBusView> input_buses;
    std::array<ConstAudioBusView, kLayerCount> layer_inputs;
    FrameCount frames;
    SampleRate sample_rate;
    RenderCapacity capacity;
    Generation active_generation;
};

std::optional<ProcessBlockView> make_block(const BlockArgs& args)
{
    return ProcessBlockView::create(
        args.main_output,
        args.layer_outputs,
        args.input_buses,
        args.layer_inputs,
        args.frames,
        args.sample_rate,
        args.capacity,
        args.active_generation,
        nullptr);
}

constexpr std::size_t kFrames = 32U;
constexpr Generation kActive{5U};

} // namespace

int main()
{
    constexpr FrameCount frames{kFrames};
    std::array<float, kFrames> main_left{};
    std::array<float, kFrames> main_right{};
    std::array<float, kFrames> input_left{};
    std::array<float, kFrames> input_right{};

    const auto main_output = AudioBusView::create(
        {std::span<float>{main_left}, std::span<float>{main_right}}, 2U, frames);
    const auto physical_input = ConstAudioBusView::create(
        {std::span<const float>{input_left}, std::span<const float>{input_right}}, 2U, frames);
    const auto short_output = AudioBusView::create(
        {std::span<float>{main_left.data(), 16U}, std::span<float>{main_right.data(), 16U}},
        2U,
        FrameCount{16U});
    const auto short_input = ConstAudioBusView::create(
        {std::span<const float>{input_left.data(), 16U},
         std::span<const float>{input_right.data(), 16U}},
        2U,
        FrameCount{16U});
    const auto rate = SampleRate::from_hz(48000.0);
    const auto exact_capacity = RenderCapacity::create(frames, kActive);
    const auto larger_capacity = RenderCapacity::create(FrameCount{64U}, kActive);
    const auto smaller_capacity = RenderCapacity::create(FrameCount{kFrames - 1U}, kActive);
    const auto older_capacity = RenderCapacity::create(frames, Generation{kActive.value - 1U});
    const auto newer_capacity = RenderCapacity::create(frames, Generation{kActive.value + 1U});

    if (!main_output || !physical_input || !short_output || !short_input || !rate
        || !exact_capacity || !larger_capacity || !smaller_capacity || !older_capacity
        || !newer_capacity)
    {
        return fail("test fixture construction failed");
    }

    const std::array<ConstAudioBusView, 1> physical_inputs{*physical_input};
    const std::array<ConstAudioBusView, 1> short_physical_inputs{*short_input};

    const BlockArgs baseline{
        *main_output,
        {*main_output, *main_output, *main_output, *main_output},
        std::span<const ConstAudioBusView>{physical_inputs},
        {*physical_input, *physical_input, *physical_input, *physical_input},
        frames,
        *rate,
        *exact_capacity,
        kActive};

    // --- Accepted baseline: capacity exactly equals block size, generation matches. ---
    const auto block = make_block(baseline);
    if (!block.has_value() || block->frames() != frames || block->sample_rate().hz() != 48000.0
        || block->input_buses().size() != 1U || block->layer_outputs().size() != kLayerCount
        || block->layer_inputs().size() != kLayerCount
        || block->main_output().channel_count() != 2U || block->capacity() != *exact_capacity
        || block->capacity().generation() != kActive || block->context() != nullptr)
    {
        return fail("valid process block at exact capacity boundary was rejected or changed");
    }

    // --- Render capacity. ---
    {
        auto args = baseline;
        args.capacity = *larger_capacity;
        const auto larger = make_block(args);
        if (!larger.has_value() || larger->capacity().max_frames() != FrameCount{64U})
        {
            return fail("block below declared capacity was rejected");
        }
    }
    {
        auto args = baseline;
        args.capacity = *smaller_capacity;
        if (make_block(args).has_value())
        {
            return fail("block exceeding declared capacity was accepted");
        }
    }

    // --- Lifecycle generation. ---
    {
        auto args = baseline;
        args.capacity = *older_capacity;
        if (make_block(args).has_value())
        {
            return fail("capacity from an older (stale) generation was accepted");
        }
    }
    {
        auto args = baseline;
        args.capacity = *newer_capacity;
        if (make_block(args).has_value())
        {
            return fail("capacity from a newer, non-active generation was accepted");
        }
    }
    {
        // Same capacity, but the active generation advanced since it was declared.
        auto args = baseline;
        args.active_generation = Generation{kActive.value + 1U};
        if (make_block(args).has_value())
        {
            return fail("capacity was accepted after the active generation advanced");
        }
    }

    // --- Zero-frame block. ---
    const auto empty_output = AudioBusView::create({}, 2U, FrameCount{0U});
    const auto empty_input = ConstAudioBusView::create({}, 2U, FrameCount{0U});
    if (!empty_output || !empty_input)
    {
        return fail("zero-frame bus fixture construction failed");
    }
    const std::array<ConstAudioBusView, 1> empty_physical_inputs{*empty_input};
    const BlockArgs zero_frame{
        *empty_output,
        {*empty_output, *empty_output, *empty_output, *empty_output},
        std::span<const ConstAudioBusView>{empty_physical_inputs},
        {*empty_input, *empty_input, *empty_input, *empty_input},
        FrameCount{0U},
        *rate,
        *exact_capacity,
        kActive};
    {
        const auto zero_block = make_block(zero_frame);
        if (!zero_block.has_value() || zero_block->frames() != FrameCount{0U})
        {
            return fail("zero-frame block with valid capacity was rejected");
        }
    }
    {
        auto args = zero_frame;
        args.capacity = *older_capacity;
        if (make_block(args).has_value())
        {
            return fail("zero-frame block with stale generation was accepted");
        }
    }

    // --- No physical inputs is a valid layout. ---
    {
        auto args = baseline;
        args.input_buses = {};
        const auto no_inputs = make_block(args);
        if (!no_inputs.has_value() || !no_inputs->input_buses().empty())
        {
            return fail("block without physical inputs was rejected");
        }
    }

    // --- Bus extent validation (each bus position individually). ---
    {
        auto args = baseline;
        args.main_output = *short_output;
        if (make_block(args).has_value())
        {
            return fail("process block accepted a main output with mismatched frame count");
        }
    }
    for (std::size_t layer = 0U; layer < kLayerCount; ++layer)
    {
        auto args = baseline;
        args.layer_outputs[layer] = *short_output;
        if (make_block(args).has_value())
        {
            return fail("process block accepted a layer output with mismatched frame count");
        }
    }
    {
        auto args = baseline;
        args.input_buses = std::span<const ConstAudioBusView>{short_physical_inputs};
        if (make_block(args).has_value())
        {
            return fail("process block accepted a physical input with mismatched frame count");
        }
    }
    for (std::size_t layer = 0U; layer < kLayerCount; ++layer)
    {
        auto args = baseline;
        args.layer_inputs[layer] = *short_input;
        if (make_block(args).has_value())
        {
            return fail("process block accepted a layer input with mismatched frame count");
        }
    }
    {
        // Buses sized for 16 frames inside a 32-frame capacity: the block size, not the
        // capacity, is the extent every bus must match.
        auto args = baseline;
        args.frames = FrameCount{16U};
        if (make_block(args).has_value())
        {
            return fail("process block accepted buses whose extent differs from block frames");
        }
    }

    std::cout << "Process block view tests passed\n";
    return 0;
}
