#include "granular/core/prepared_sample_generation.hpp"
#include "granular/engine/sampler_layer.hpp"

#include <array>
#include <cmath>
#include <iostream>
#include <memory>
#include <optional>
#include <type_traits>
#include <utility>

namespace {
using namespace granular::core;

struct SamplerLayerRuntimeState final {
    explicit SamplerLayerRuntimeState(SampleBufferView borrowed_sample) noexcept
        : sample{borrowed_sample} {}

    SamplerLayerRuntimeState(const SamplerLayerRuntimeState&) = delete;
    SamplerLayerRuntimeState& operator=(const SamplerLayerRuntimeState&) = delete;
    SamplerLayerRuntimeState(SamplerLayerRuntimeState&&) = delete;
    SamplerLayerRuntimeState& operator=(SamplerLayerRuntimeState&&) = delete;

    SampleBufferView sample;
    std::array<SamplerVoice, 2U> voices{};
    std::optional<SamplerLayer> layer;
    std::optional<EnvelopeParameters> envelope;

    bool prepare() noexcept {
        auto parameters = EnvelopeParameters::create(0U, 0U, 1.0F, 2U);
        auto prepared_layer = SamplerLayer::create(voices);
        if (!parameters || !prepared_layer)
            return false;
        envelope.emplace(*parameters);
        // The layer borrows the voice array above. Bind this span only after the
        // containing runtime state has reached its final generation-owned address.
        layer.emplace(std::move(*prepared_layer));
        return true;
    }

    bool note_on(std::uint8_t note, double start, double increment) noexcept {
        if (!layer || !envelope)
            return false;
        auto cursor = SamplerPlaybackCursor::create(
            sample, 0U, sample.frames().value, start, increment);
        return cursor && layer->note_on(note, std::move(*cursor), *envelope, false);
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
};

using Generation = PreparedSampleGeneration<SamplerLayerRuntimeState>;

int fail(const char* message) {
    std::cerr << message << '\n';
    return 1;
}

bool near(float actual, float expected) noexcept {
    return std::abs(actual - expected) <= 1.0e-5F;
}

int test_generation_owns_sampler_layer_and_voice_pool() {
    auto asset = PreparedSampleAsset::create_stereo(
        {0.5F, 0.5F, 0.5F, 0.5F, 0.5F, 0.5F, 0.5F, 0.5F},
        {-0.25F, -0.25F, -0.25F, -0.25F, -0.25F, -0.25F, -0.25F, -0.25F});
    auto generation = Generation::prepare(
        std::move(asset),
        [](const SampleBufferView& view, std::optional<SamplerLayerRuntimeState>& slot) {
            return slot.emplace(view).prepare();
        });
    if (!generation)
        return fail("Sampler layer generation preparation failed");

    static_assert(!std::is_move_constructible_v<SamplerLayerRuntimeState>);
    auto& state = generation->runtime_state();
    if (!state.note_on(60U, 0.0, 1.0) || !state.note_on(64U, 0.0, 1.0))
        return fail("generation-owned Sampler layer rejected available voices");
    if (state.note_on(67U, 0.0, 1.0))
        return fail("generation-owned Sampler layer exceeded caller-supplied capacity");
    if (state.active_voice_count() != 2U || state.rejected_note_count() != 1U)
        return fail("Sampler layer voice capacity accounting mismatch");

    std::array<float, 2U> left{};
    std::array<float, 2U> right{};
    if (!state.render_add(left, right)
        || !near(left[0], 1.0F) || !near(left[1], 1.0F)
        || !near(right[0], -0.5F) || !near(right[1], -0.5F))
        return fail("generation-owned Sampler voices did not render stereo PCM");

    state.note_off(60U);
    std::array<float, 1U> release_left{};
    std::array<float, 1U> release_right{};
    if (!state.render_add(release_left, release_right)
        || !near(release_left[0], 0.75F) || !near(release_right[0], -0.375F)
        || state.active_voice_count() != 2U)
        return fail("Sampler voice release did not progress independently");

    release_left.fill(0.0F);
    release_right.fill(0.0F);
    if (!state.render_add(release_left, release_right)
        || !near(release_left[0], 0.5F) || !near(release_right[0], -0.25F)
        || state.active_voice_count() != 1U)
        return fail("released Sampler voice did not retire at envelope Idle");

    if (!state.note_on(67U, 0.0, 1.0) || state.active_voice_count() != 2U)
        return fail("retired Sampler voice slot was not reusable");
    return 0;
}
} // namespace

int main() {
    if (test_generation_owns_sampler_layer_and_voice_pool() != 0)
        return 1;
    std::cout << "Prepared Sampler layer generation tests passed\n";
    return 0;
}
