#include "granular/core/audio_process_contract.hpp"
#include "gs/test/RtGuard.h"

#include <array>
#include <cstddef>
#include <iostream>
#include <optional>
#include <span>
#include <type_traits>
#include <utility>

namespace
{

using granular::core::AudioBusView;
using granular::core::AudioProcessResult;
using granular::core::ConstAudioBusView;
using granular::core::FrameCount;
using granular::core::Generation;
using granular::core::kLayerCount;
using granular::core::ProcessBlockView;
using granular::core::RenderCapacity;
using granular::core::SampleRate;
using granular::core::process_audio_block;

int fail(const char* message)
{
    std::cerr << message << '\n';
    return 1;
}

template <std::size_t Frames>
struct Fixture
{
    std::array<std::array<float, Frames>, 2> main_samples{};
    std::array<std::array<std::array<float, Frames>, 2>, kLayerCount> layer_samples{};

    void fill_outputs(float value) noexcept
    {
        for (auto& channel : main_samples)
            channel.fill(value);
        for (auto& layer : layer_samples)
            for (auto& channel : layer)
                channel.fill(value);
    }

    [[nodiscard]] std::optional<ProcessBlockView> make_block() noexcept
    {
        constexpr FrameCount frames{Frames};
        constexpr Generation generation{17U};

        const auto main = AudioBusView::create(
            {std::span<float>{main_samples[0]}, std::span<float>{main_samples[1]}},
            2U,
            frames);
        if (!main)
            return std::nullopt;

        const auto output0 = AudioBusView::create(
            {std::span<float>{layer_samples[0][0]}, std::span<float>{layer_samples[0][1]}},
            2U, frames);
        const auto output1 = AudioBusView::create(
            {std::span<float>{layer_samples[1][0]}, std::span<float>{layer_samples[1][1]}},
            2U, frames);
        const auto output2 = AudioBusView::create(
            {std::span<float>{layer_samples[2][0]}, std::span<float>{layer_samples[2][1]}},
            2U, frames);
        const auto output3 = AudioBusView::create(
            {std::span<float>{layer_samples[3][0]}, std::span<float>{layer_samples[3][1]}},
            2U, frames);
        if (!output0 || !output1 || !output2 || !output3)
            return std::nullopt;
        const std::array<AudioBusView, kLayerCount> outputs{
            *output0, *output1, *output2, *output3};

        const auto empty_input = ConstAudioBusView::create({}, 0U, frames);
        if (!empty_input)
            return std::nullopt;
        const std::array<ConstAudioBusView, kLayerCount> layer_inputs{
            *empty_input, *empty_input, *empty_input, *empty_input};

        const auto sample_rate = SampleRate::from_hz(48000.0);
        const auto capacity = RenderCapacity::create(FrameCount{Frames == 0U ? 1U : Frames}, generation);
        if (!sample_rate || !capacity)
            return std::nullopt;

        return ProcessBlockView::create(
            *main,
            outputs,
            std::span<const ConstAudioBusView>{},
            layer_inputs,
            frames,
            *sample_rate,
            *capacity,
            generation,
            nullptr);
    }
};

struct SuccessfulProcessor
{
    int calls{0};

    bool operator()(ProcessBlockView& block) noexcept
    {
        ++calls;
        for (std::size_t channel = 0U; channel < block.main_output().channel_count(); ++channel)
        {
            auto samples = block.main_output().channel(channel);
            for (auto& sample : samples)
                sample = 0.25F;
        }
        for (const auto& bus : block.layer_outputs())
        {
            for (std::size_t channel = 0U; channel < bus.channel_count(); ++channel)
            {
                auto samples = bus.channel(channel);
                for (auto& sample : samples)
                    sample = -0.5F;
            }
        }
        return true;
    }
};

struct PartialFailureProcessor
{
    int calls{0};

    bool operator()(ProcessBlockView& block) noexcept
    {
        ++calls;
        if (block.frames().value != 0U)
        {
            block.main_output().channel(0U)[0] = 123.0F;
            block.layer_outputs()[2].channel(1U)[block.frames().value - 1U] = -456.0F;
        }
        return false;
    }
};

struct FailureWithoutWritesProcessor
{
    bool operator()(ProcessBlockView&) noexcept
    {
        return false;
    }
};

struct ThrowingProcessor
{
    bool operator()(ProcessBlockView&)
    {
        return true;
    }
};

static_assert(std::is_nothrow_invocable_r_v<bool, SuccessfulProcessor&, ProcessBlockView&>);
static_assert(!std::is_nothrow_invocable_r_v<bool, ThrowingProcessor&, ProcessBlockView&>);
static_assert(noexcept(process_audio_block(
    std::declval<SuccessfulProcessor&>(),
    std::declval<ProcessBlockView&>())));

template <std::size_t Frames>
bool all_outputs_equal(const Fixture<Frames>& fixture, float expected) noexcept
{
    for (const auto& channel : fixture.main_samples)
        for (const auto sample : channel)
            if (sample != expected)
                return false;

    for (const auto& layer : fixture.layer_samples)
        for (const auto& channel : layer)
            for (const auto sample : channel)
                if (sample != expected)
                    return false;

    return true;
}

int test_successful_full_block_write()
{
    Fixture<32U> fixture;
    fixture.fill_outputs(9.0F);
    auto block = fixture.make_block();
    if (!block)
        return fail("valid non-empty block fixture failed");

    SuccessfulProcessor processor{};
    const auto result = process_audio_block(processor, *block);
    if (result != AudioProcessResult::Processed || processor.calls != 1)
        return fail("successful processor was not invoked exactly once");

    for (const auto& channel : fixture.main_samples)
        for (const auto sample : channel)
            if (sample != 0.25F)
                return fail("successful main output was changed by wrapper");

    for (const auto& layer : fixture.layer_samples)
        for (const auto& channel : layer)
            for (const auto sample : channel)
                if (sample != -0.5F)
                    return fail("successful layer output was changed by wrapper");

    return 0;
}

int test_failure_silences_every_output()
{
    Fixture<32U> fixture;
    fixture.fill_outputs(7.0F);
    auto block = fixture.make_block();
    if (!block)
        return fail("failure-path block fixture failed");

    PartialFailureProcessor processor{};
    const auto result = process_audio_block(processor, *block);
    if (result != AudioProcessResult::ProcessorFailedSilenced || processor.calls != 1)
        return fail("processor failure did not return the silenced-failure result");

    if (!all_outputs_equal(fixture, 0.0F))
        return fail("partial processor output escaped instead of silence");

    return 0;
}

int test_inactive_outputs_are_not_accessed()
{
    Fixture<16U> fixture;
    fixture.fill_outputs(8.0F);
    auto baseline = fixture.make_block();
    if (!baseline)
        return fail("inactive-output baseline block fixture failed");

    const auto inactive_bus = AudioBusView::create({}, 0U, baseline->frames());
    if (!inactive_bus)
        return fail("inactive output bus fixture failed");

    auto layer_outputs = baseline->layer_outputs();
    layer_outputs[1] = *inactive_bus;
    auto block = ProcessBlockView::create(
        *inactive_bus,
        layer_outputs,
        baseline->input_buses(),
        baseline->layer_inputs(),
        baseline->frames(),
        baseline->sample_rate(),
        baseline->capacity(),
        baseline->capacity().generation(),
        baseline->context());
    if (!block)
        return fail("ProcessBlockView rejected inactive output buses");

    FailureWithoutWritesProcessor processor{};
    if (process_audio_block(processor, *block)
        != AudioProcessResult::ProcessorFailedSilenced)
        return fail("inactive-output failure path returned an unexpected result");

    for (const auto& channel : fixture.main_samples)
        for (const auto sample : channel)
            if (sample != 8.0F)
                return fail("inactive main output storage was accessed");

    for (std::size_t layer = 0U; layer < kLayerCount; ++layer)
    {
        const float expected = layer == 1U ? 8.0F : 0.0F;
        for (const auto& channel : fixture.layer_samples[layer])
            for (const auto sample : channel)
                if (sample != expected)
                    return fail("inactive layer output was accessed or active output was not cleared");
    }

    return 0;
}

int test_zero_frame_is_noop()
{
    Fixture<0U> fixture;
    auto block = fixture.make_block();
    if (!block || block->frames() != FrameCount{0U})
        return fail("zero-frame block fixture was rejected");

    PartialFailureProcessor processor{};
    const auto result = process_audio_block(processor, *block);
    if (result != AudioProcessResult::Processed || processor.calls != 0)
        return fail("zero-frame block invoked the processor");

    return 0;
}

int test_selected_realtime_allocation_guard()
{
    Fixture<64U> fixture;
    fixture.fill_outputs(3.0F);
    auto block = fixture.make_block();
    if (!block)
        return fail("RtGuard fixture block construction failed");

    PartialFailureProcessor processor{};
    gs::test::resetRealtimeViolations();
    {
        gs::test::RealtimeSectionGuard guard;
        if (process_audio_block(processor, *block)
            != AudioProcessResult::ProcessorFailedSilenced)
            return fail("guarded failure path returned an unexpected result");
    }

    if (gs::test::realtimeViolationCount() != 0U)
        return fail("Audio Path wrapper triggered selected allocation/deallocation guard");
    if (!all_outputs_equal(fixture, 0.0F))
        return fail("guarded failure path did not silence all outputs");

    return 0;
}

} // namespace

int main()
{
    if (test_successful_full_block_write() != 0)
        return 1;
    if (test_failure_silences_every_output() != 0)
        return 1;
    if (test_inactive_outputs_are_not_accessed() != 0)
        return 1;
    if (test_zero_frame_is_noop() != 0)
        return 1;
    if (test_selected_realtime_allocation_guard() != 0)
        return 1;

    std::cout << "Audio process contract tests passed\n";
    return 0;
}
