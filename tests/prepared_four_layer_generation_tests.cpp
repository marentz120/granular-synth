#include "granular/engine/prepared_four_layer_generation.hpp"
#include "gs/test/RtGuard.h"

#include <array>
#include <cmath>
#include <iostream>
#include <memory>
#include <optional>
#include <span>
#include <type_traits>
#include <utility>
#include <vector>

namespace
{
using namespace granular::core;

int fail(const char* message)
{
    std::cerr << message << '\n';
    return 1;
}

bool near(float actual, float expected) noexcept
{
    return std::abs(actual - expected) <= 1.0e-5F;
}

template <std::size_t Frames>
struct BlockFixture final
{
    std::array<std::array<float, Frames>, 2U> main{};
    std::array<std::array<std::array<float, Frames>, 2U>, kLayerCount> layers{};

    [[nodiscard]] std::optional<ProcessBlockView> make_block()
    {
        constexpr FrameCount frame_count{Frames};
        constexpr Generation generation{91U};
        const auto main_bus = AudioBusView::create(
            {std::span<float>{main[0]}, std::span<float>{main[1]}}, 2U, frame_count);
        const auto empty_input = ConstAudioBusView::create({}, 0U, frame_count);
        if (!main_bus || !empty_input)
            return std::nullopt;

        std::array<AudioBusView, kLayerCount> layer_outputs{
            *main_bus, *main_bus, *main_bus, *main_bus};
        std::array<ConstAudioBusView, kLayerCount> layer_inputs{
            *empty_input, *empty_input, *empty_input, *empty_input};
        for (std::size_t index = 0U; index < kLayerCount; ++index)
        {
            auto bus = AudioBusView::create(
                {std::span<float>{layers[index][0]},
                 std::span<float>{layers[index][1]}},
                2U, frame_count);
            if (!bus)
                return std::nullopt;
            layer_outputs[index] = *bus;
            layer_inputs[index] = *empty_input;
        }

        const auto rate = SampleRate::from_hz(48000.0);
        const auto capacity = RenderCapacity::create(frame_count, generation);
        if (!rate || !capacity)
            return std::nullopt;
        return ProcessBlockView::create(
            *main_bus, layer_outputs, std::span<const ConstAudioBusView>{},
            layer_inputs, frame_count, *rate, *capacity, generation, nullptr);
    }
};

[[nodiscard]] PreparedLayerPreparation sampler_spec(float value)
{
    return SamplerLayerPreparation{
        PreparedSampleAsset::create_mono(std::vector<float>(64U, value)), 2U};
}

[[nodiscard]] PreparedLayerPreparation granular_spec(float value)
{
    GranularLayerPreparation preparation{};
    preparation.asset = PreparedSampleAsset::create_mono(
        std::vector<float>(64U, value));
    preparation.voice_capacity = 2U;
    preparation.grains_per_voice = 8U;
    preparation.window = {1.0F, 1.0F, 1.0F, 1.0F};
    preparation.grain_size_frames = 4U;
    preparation.spawn_interval_frames = 4U;
    preparation.initial_scan_position = 0.0;
    preparation.scan_increment = 0.0;
    preparation.default_playback_increment = 1.0;
    return preparation;
}

[[nodiscard]] PreparedLayerPreparation stereo_sampler_spec(float left, float right)
{
    return SamplerLayerPreparation{
        PreparedSampleAsset::create_stereo(
            std::vector<float>(8U, left), std::vector<float>(8U, right)),
        2U};
}

[[nodiscard]] PreparedLayerPreparation stereo_granular_spec(float left, float right)
{
    GranularLayerPreparation preparation{};
    preparation.asset = PreparedSampleAsset::create_stereo(
        std::vector<float>(8U, left), std::vector<float>(8U, right));
    preparation.voice_capacity = 2U;
    preparation.grains_per_voice = 8U;
    preparation.window = {1.0F, 1.0F, 1.0F, 1.0F};
    preparation.grain_size_frames = 4U;
    preparation.spawn_interval_frames = 4U;
    preparation.initial_scan_position = 0.0;
    preparation.scan_increment = 0.0;
    preparation.default_playback_increment = 1.0;
    return preparation;
}

int test_stereo_pcm_preserved_by_sampler_and_granular_aggregate()
{
    std::array<PreparedLayerPreparation, kLayerCount> specifications{
        stereo_sampler_spec(0.25F, 0.5F),
        stereo_granular_spec(0.75F, 0.125F),
        sampler_spec(0.0F),
        granular_spec(0.0F),
    };
    auto generation = PreparedFourLayerGeneration::prepare(
        std::move(specifications), 4U);
    const auto envelope = EnvelopeParameters::create(0U, 0U, 1.0F, 0U);
    if (!generation || !envelope)
        return fail("stereo aggregate preparation failed");
    if (!generation->sampler_note_on(0U, 60U, 0.0, 1.0, *envelope)
        || !generation->granular_note_on(1U, 61U, *envelope, 1.0))
        return fail("stereo Sampler/Granular note-on failed");

    BlockFixture<4U> fixture;
    auto block = fixture.make_block();
    if (!block)
        return fail("stereo aggregate process block creation failed");

    gs::test::resetRealtimeViolations();
    {
        gs::test::RealtimeSectionGuard guard;
        if (process_audio_block(*generation, *block) != AudioProcessResult::Processed)
            return fail("stereo aggregate offline render failed");
    }
    if (gs::test::realtimeViolationCount() != 0U)
        return fail("stereo aggregate render allocated or deallocated");

    for (std::size_t frame = 0U; frame < 4U; ++frame)
    {
        if (!near(fixture.layers[0][0][frame], 0.25F)
            || !near(fixture.layers[0][1][frame], 0.5F)
            || !near(fixture.layers[1][0][frame], 0.75F)
            || !near(fixture.layers[1][1][frame], 0.125F)
            || !near(fixture.layers[2][0][frame], 0.0F)
            || !near(fixture.layers[3][1][frame], 0.0F)
            || !near(fixture.main[0][frame], 1.0F)
            || !near(fixture.main[1][frame], 0.625F))
            return fail("stereo layer routing or master summation changed channel data");
    }
    return 0;
}

int test_all_sampler_all_granular_and_mixed_aggregates()
{
    const auto envelope = EnvelopeParameters::create(0U, 0U, 1.0F, 0U);
    if (!envelope)
        return fail("four-layer envelope fixture failed");

    // Exercise the complete Cartesian product: 2^4 concrete Sampler/Granular layouts.
    for (std::size_t mask = 0U; mask < (1U << kLayerCount); ++mask)
    {
        std::array<bool, kLayerCount> combination{};
        std::array<PreparedLayerPreparation, kLayerCount> specifications{};
        for (std::size_t index = 0U; index < kLayerCount; ++index)
        {
            combination[index] = (mask & (1U << index)) != 0U;
            const float value = static_cast<float>(index + 1U);
            specifications[index] = combination[index]
                ? sampler_spec(value) : granular_spec(value);
        }

        auto generation = PreparedFourLayerGeneration::prepare(
            std::move(specifications), 4U);
        if (!generation)
            return fail("valid four-layer combination failed preparation");

        for (std::size_t index = 0U; index < kLayerCount; ++index)
        {
            const auto start_note = [&](std::uint8_t note) {
                return combination[index]
                    ? generation->sampler_note_on(
                        index, note, 0.0, 1.0, *envelope)
                    : generation->granular_note_on(
                        index, note, *envelope, 1.0);
            };
            if (!start_note(60U) || !start_note(64U))
                return fail("prepared four-layer slot rejected available voices");
            if (start_note(67U))
                return fail("prepared four-layer slot exceeded caller-supplied voice capacity");
        }

        // Render through the production process-block contract in two variable-size
        // blocks, not through a manually assembled set of borrowed LayerEngine pointers.
        BlockFixture<2U> first;
        BlockFixture<2U> second;
        auto first_block = first.make_block();
        auto second_block = second.make_block();
        if (!first_block || !second_block)
            return fail("four-layer aggregate offline blocks could not be prepared");

        gs::test::resetRealtimeViolations();
        {
            gs::test::RealtimeSectionGuard guard;
            if (process_audio_block(*generation, *first_block) != AudioProcessResult::Processed
                || process_audio_block(*generation, *second_block) != AudioProcessResult::Processed)
                return fail("prepared four-layer aggregate offline render failed");
        }
        if (gs::test::realtimeViolationCount() != 0U)
            return fail("prepared four-layer offline render allocated or deallocated");

        for (std::size_t index = 0U; index < kLayerCount; ++index)
        {
            const float expected = 2.0F * static_cast<float>(index + 1U);
            for (std::size_t frame = 0U; frame < 2U; ++frame)
            {
                if (!near(first.layers[index][0][frame], expected)
                    || !near(first.layers[index][1][frame], expected)
                    || !near(second.layers[index][0][frame], expected)
                    || !near(second.layers[index][1][frame], expected))
                    return fail("aggregate layer routing changed across offline block boundary");
            }
        }
        for (std::size_t frame = 0U; frame < 2U; ++frame)
        {
            if (!near(first.main[0][frame], 20.0F)
                || !near(first.main[1][frame], 20.0F)
                || !near(second.main[0][frame], 20.0F)
                || !near(second.main[1][frame], 20.0F))
                return fail("aggregate master sum did not remain deterministic across blocks");
        }

        // Note-off must route to one layer only, then retire without RT allocation.
        for (std::size_t index = 0U; index < kLayerCount; ++index)
        {
            generation->note_off(index, 60U);
            BlockFixture<4U> one_note_left;
            auto one_note_block = one_note_left.make_block();
            if (!one_note_block)
                return fail("post-note-off block creation failed");
            gs::test::resetRealtimeViolations();
            {
                gs::test::RealtimeSectionGuard guard;
                if (!generation->process(*one_note_block))
                    return fail("post-note-off render failed");
            }
            if (gs::test::realtimeViolationCount() != 0U)
                return fail("note-off render allocated or deallocated");
            for (std::size_t layer = 0U; layer < kLayerCount; ++layer)
            {
                const float voice_count = layer < index
                    ? 0.0F : (layer == index ? 1.0F : 2.0F);
                const float expected = voice_count * static_cast<float>(layer + 1U);
                for (std::size_t frame = 0U; frame < 4U; ++frame)
                {
                    if (!near(one_note_left.layers[layer][0][frame], expected)
                        || !near(one_note_left.layers[layer][1][frame], expected))
                    {
                        std::cerr << "Note-off mismatch: combination=" << mask
                                  << " selected_layer=" << index
                                  << " output_layer=" << layer
                                  << " frame=" << frame
                                  << " expected=" << expected
                                  << " left=" << one_note_left.layers[layer][0][frame]
                                  << " right=" << one_note_left.layers[layer][1][frame]
                                  << std::endl;
                        return fail("note-off affected an unrelated layer or lost the remaining note");
                    }
                }
            }

            generation->note_off(index, 64U);
            BlockFixture<4U> silent_after_release;
            auto silent_block = silent_after_release.make_block();
            if (!silent_block)
                return fail("post-release silent block creation failed");
            gs::test::resetRealtimeViolations();
            {
                gs::test::RealtimeSectionGuard guard;
                if (!generation->process(*silent_block))
                    return fail("post-release silent render failed");
            }
            if (gs::test::realtimeViolationCount() != 0U)
                return fail("post-release render allocated or deallocated");
            for (std::size_t frame = 0U; frame < 4U; ++frame)
            {
                if (!near(silent_after_release.layers[index][0][frame], 0.0F)
                    || !near(silent_after_release.layers[index][1][frame], 0.0F))
                    return fail("note-off did not retire the selected layer's voices/grains");
            }
        }
    }
    return 0;
}

int test_failed_preparation_and_coordinator_replacement()
{
    using Coordinator =
        RuntimeActivationCoordinator<std::unique_ptr<PreparedFourLayerGeneration>, 2U, 1U>;

    auto make_valid = [] {
        std::array<PreparedLayerPreparation, kLayerCount> specifications{
            sampler_spec(1.0F), granular_spec(2.0F),
            sampler_spec(3.0F), granular_spec(4.0F)};
        return PreparedFourLayerGeneration::prepare(
            std::move(specifications), 4U);
    };

    auto activate_all_layers = [](PreparedFourLayerGeneration& generation) {
        const auto envelope = EnvelopeParameters::create(0U, 0U, 1.0F, 0U);
        if (!envelope)
            return false;
        for (std::size_t index = 0U; index < kLayerCount; ++index)
        {
            const bool started = (index % 2U == 0U)
                ? generation.sampler_note_on(index, 60U, 0.0, 1.0, *envelope)
                : generation.granular_note_on(index, 60U, *envelope, 1.0);
            if (!started)
                return false;
        }
        return true;
    };

    Coordinator coordinator;
    auto first = make_valid();
    if (!first || !activate_all_layers(*first))
        return fail("initial active generation preparation failed");
    if (!coordinator.try_publish(std::move(first)) || first)
        return fail("initial complete generation publication failed");

    gs::test::resetRealtimeViolations();
    RenderBoundaryResult initial_activation{};
    {
        gs::test::RealtimeSectionGuard guard;
        initial_activation = coordinator.render_boundary();
    }
    if (initial_activation != RenderBoundaryResult::Activated
        || gs::test::realtimeViolationCount() != 0U)
        return fail("initial complete generation activation was not RT-safe");

    const auto render_active_generation = [&coordinator]() {
        BlockFixture<4U> fixture;
        auto block = fixture.make_block();
        if (!block)
            return false;

        bool processed = false;
        gs::test::resetRealtimeViolations();
        {
            gs::test::RealtimeSectionGuard guard;
            processed = coordinator.process_active(
                [&block](std::unique_ptr<PreparedFourLayerGeneration>& active) noexcept {
                    return active
                        && process_audio_block(*active, *block) == AudioProcessResult::Processed;
                });
        }
        if (!processed || gs::test::realtimeViolationCount() != 0U)
            return false;

        for (std::size_t layer = 0U; layer < kLayerCount; ++layer)
        {
            const float expected = static_cast<float>(layer + 1U);
            for (std::size_t frame = 0U; frame < 4U; ++frame)
            {
                if (!near(fixture.layers[layer][0][frame], expected)
                    || !near(fixture.layers[layer][1][frame], expected))
                    return false;
            }
        }
        for (std::size_t frame = 0U; frame < 4U; ++frame)
        {
            if (!near(fixture.main[0][frame], 10.0F)
                || !near(fixture.main[1][frame], 10.0F))
                return false;
        }
        return true;
    };

    if (!render_active_generation())
        return fail("active aggregate did not render through the existing Coordinator");

    std::array<PreparedLayerPreparation, kLayerCount> invalid_specifications{
        sampler_spec(1.0F), granular_spec(2.0F),
        sampler_spec(3.0F), granular_spec(4.0F)};
    auto* invalid_sampler =
        std::get_if<SamplerLayerPreparation>(&invalid_specifications[0]);
    if (invalid_sampler == nullptr)
        return fail("invalid Sampler preparation fixture construction failed");
    invalid_sampler->voice_capacity = 0U;
    auto rejected_sampler = PreparedFourLayerGeneration::prepare(
        std::move(invalid_specifications), 4U);
    if (rejected_sampler || !coordinator.has_active_for_testing())
        return fail("failed Sampler preparation disturbed the active generation");

    std::array<PreparedLayerPreparation, kLayerCount> invalid_granular_specifications{
        sampler_spec(1.0F), granular_spec(2.0F),
        sampler_spec(3.0F), granular_spec(4.0F)};
    auto* invalid_granular =
        std::get_if<GranularLayerPreparation>(&invalid_granular_specifications[1]);
    if (invalid_granular == nullptr)
        return fail("invalid Granular preparation fixture construction failed");
    invalid_granular->grains_per_voice = 0U;
    auto rejected_granular = PreparedFourLayerGeneration::prepare(
        std::move(invalid_granular_specifications), 4U);
    if (rejected_granular || !coordinator.has_active_for_testing())
        return fail("failed Granular preparation disturbed the active generation");

    auto rejected_capacity = PreparedFourLayerGeneration::prepare(
        std::array<PreparedLayerPreparation, kLayerCount>{
            sampler_spec(1.0F), sampler_spec(2.0F),
            sampler_spec(3.0F), sampler_spec(4.0F)},
        0U);
    if (rejected_capacity || !coordinator.has_active_for_testing())
        return fail("invalid render capacity disturbed the active generation");

    if (!render_active_generation())
        return fail("active aggregate stopped rendering after failed candidate preparation");

    auto second = make_valid();
    if (!second || !coordinator.try_publish(std::move(second)) || second)
        return fail("replacement generation publication failed");
    gs::test::resetRealtimeViolations();
    RenderBoundaryResult replacement_activation{};
    {
        gs::test::RealtimeSectionGuard guard;
        replacement_activation = coordinator.render_boundary();
    }
    if (replacement_activation != RenderBoundaryResult::Activated
        || gs::test::realtimeViolationCount() != 0U)
        return fail("replacement generation activation was not RT-safe");

    auto retired = coordinator.try_take_retired();
    if (!retired || !*retired)
        return fail("prior complete generation was not retired for Housekeeping");

    coordinator.request_stop();
    gs::test::resetRealtimeViolations();
    RenderBoundaryResult stop_result{};
    {
        gs::test::RealtimeSectionGuard guard;
        stop_result = coordinator.render_boundary();
    }
    if (stop_result != RenderBoundaryResult::StopAcknowledged
        || gs::test::realtimeViolationCount() != 0U)
        return fail("Render stop acknowledgement was not RT-safe");
    auto active = coordinator.take_active_after_stop();
    if (!active || !*active)
        return fail("active generation was not transferred after stop acknowledgement");
    return 0;
}
} // namespace

int main()
{
    static_assert(!std::is_copy_constructible_v<PreparedFourLayerGeneration>);
    static_assert(!std::is_move_constructible_v<PreparedFourLayerGeneration>);

    if (test_stereo_pcm_preserved_by_sampler_and_granular_aggregate() != 0
        || test_all_sampler_all_granular_and_mixed_aggregates() != 0
        || test_failed_preparation_and_coordinator_replacement() != 0)
        return 1;

    std::cout << "Prepared four-layer generation tests passed\n";
    return 0;
}
