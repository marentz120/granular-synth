#include "granular/core/prepared_sample_generation.hpp"
#include "granular/engine/granular_layer.hpp"
#include "gs/test/RtGuard.h"

#include <array>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <memory>
#include <optional>
#include <span>
#include <type_traits>
#include <utility>
#include <vector>

namespace {
using namespace granular::core;

struct GranularLayerRuntimeState final {
    explicit GranularLayerRuntimeState(SampleBufferView borrowed_sample) noexcept
        : sample{borrowed_sample} {}

    GranularLayerRuntimeState(const GranularLayerRuntimeState&) = delete;
    GranularLayerRuntimeState& operator=(const GranularLayerRuntimeState&) = delete;
    GranularLayerRuntimeState(GranularLayerRuntimeState&&) = delete;
    GranularLayerRuntimeState& operator=(GranularLayerRuntimeState&&) = delete;

    SampleBufferView sample;
    std::vector<float> window;
    std::vector<std::vector<GrainState>> grain_storage;
    std::vector<GranularVoice> voices;
    std::optional<GranularLayer> layer;

    bool prepare(std::size_t voice_capacity,
                 std::size_t grains_per_voice,
                 std::vector<float> prepared_window,
                 std::size_t grain_size,
                 std::size_t spawn_interval) {
        if (voice_capacity == 0U || grains_per_voice == 0U || prepared_window.empty())
            return false;

        window = std::move(prepared_window);
        grain_storage.reserve(voice_capacity);
        voices.reserve(voice_capacity);
        for (std::size_t index = 0U; index < voice_capacity; ++index) {
            grain_storage.emplace_back(grains_per_voice);
            auto voice = GranularVoice::create(
                sample, grain_storage.back(), window, 0U, sample.frames().value,
                grain_size, spawn_interval, 0.0, 0.0, 1.0);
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

    bool note_on(std::uint8_t note, EnvelopeParameters envelope,
                 double playback_increment) noexcept {
        return layer && layer->note_on(note, envelope, playback_increment);
    }

    void note_off(std::uint8_t note) noexcept {
        if (layer)
            layer->note_off(note);
    }

    bool render_add(std::span<float> left, std::span<float> right) noexcept {
        return layer && layer->render_add(left, right);
    }

    [[nodiscard]] std::size_t active_voice_count() const noexcept {
        return layer ? layer->active_voice_count() : 0U;
    }

    [[nodiscard]] std::uint64_t rejected_note_count() const noexcept {
        return layer ? layer->rejected_note_count() : 0U;
    }

    [[nodiscard]] std::size_t active_grain_count() const noexcept {
        std::size_t count = 0U;
        for (const auto& voice : voices)
            count += voice.active_grain_count();
        return count;
    }
};

using Generation = PreparedSampleGeneration<GranularLayerRuntimeState>;

int fail(const char* message) {
    std::cerr << message << '\\n';
    return 1;
}

bool near(float actual, float expected, float tolerance = 1.0e-5F) noexcept {
    return std::abs(actual - expected) <= tolerance;
}

int test_generation_owns_granular_layer_voices_and_grain_storage() {
    auto asset = PreparedSampleAsset::create_mono(
        {1.0F, 1.0F, 1.0F, 1.0F, 1.0F, 1.0F, 1.0F, 1.0F,
         1.0F, 1.0F, 1.0F, 1.0F, 1.0F, 1.0F, 1.0F, 1.0F});
    auto generation = Generation::prepare(
        std::move(asset),
        [](const SampleBufferView& view,
           std::optional<GranularLayerRuntimeState>& slot) {
            auto& state = slot.emplace(view);
            return state.prepare(2U, 8U, {1.0F, 1.0F, 1.0F, 1.0F}, 4U, 1U);
        });
    if (!generation)
        return fail("Granular layer generation preparation failed");

    static_assert(!std::is_move_constructible_v<GranularLayerRuntimeState>);
    auto& state = generation->runtime_state();
    const auto envelope = EnvelopeParameters::create(0U, 0U, 1.0F, 2U);
    if (!envelope)
        return fail("Granular generation envelope preparation failed");
    if (!state.note_on(60U, *envelope, 1.0)
        || !state.note_on(64U, *envelope, 1.0))
        return fail("generation-owned GranularLayer rejected available voices");
    if (state.note_on(67U, *envelope, 1.0)
        || state.active_voice_count() != 2U
        || state.rejected_note_count() != 1U)
        return fail("Granular voice capacity was not enforced deterministically");

    std::array<float, 2U> left{};
    std::array<float, 2U> right{};
    if (!state.render_add(left, right) || state.active_grain_count() == 0U
        || !(left[0] > 0.0F) || !(left[1] > 0.0F))
        return fail("generation-owned Granular voices did not spawn and render grains");

    state.note_off(60U);
    left.fill(0.0F);
    right.fill(0.0F);
    if (!state.render_add(left, right) || state.active_voice_count() != 1U)
        return fail("released Granular voice did not retire at envelope Idle");
    if (!state.note_on(67U, *envelope, 1.0) || state.active_voice_count() != 2U)
        return fail("retired Granular voice slot was not reusable");
    return 0;
}

int test_granular_generation_render_path_has_no_selected_allocations() {
    auto asset = PreparedSampleAsset::create_mono(
        {0.5F, 0.5F, 0.5F, 0.5F, 0.5F, 0.5F, 0.5F, 0.5F});
    auto generation = Generation::prepare(
        std::move(asset),
        [](const SampleBufferView& view,
           std::optional<GranularLayerRuntimeState>& slot) {
            auto& state = slot.emplace(view);
            return state.prepare(1U, 4U, {1.0F, 1.0F, 1.0F}, 3U, 1U);
        });
    const auto envelope = EnvelopeParameters::create(0U, 0U, 1.0F, 2U);
    if (!generation || !envelope || !generation->runtime_state().note_on(60U, *envelope, 1.0))
        return fail("Granular RT guard fixture setup failed");

    std::array<float, 8U> left{};
    std::array<float, 8U> right{};
    gs::test::resetRealtimeViolations();
    {
        gs::test::RealtimeSectionGuard guard;
        if (!generation->runtime_state().render_add(left, right))
            return fail("guarded Granular generation render failed");
        generation->runtime_state().note_off(60U);
        if (!generation->runtime_state().render_add(left, right))
            return fail("guarded Granular generation release failed");
    }
    if (gs::test::realtimeViolationCount() != 0U)
        return fail("Granular generation triggered selected allocation/deallocation guard");
    return 0;
}
} // namespace

int main() {
    if (test_generation_owns_granular_layer_voices_and_grain_storage() != 0
        || test_granular_generation_render_path_has_no_selected_allocations() != 0)
        return 1;
    std::cout << "Prepared Granular layer generation tests passed\\n";
    return 0;
}
