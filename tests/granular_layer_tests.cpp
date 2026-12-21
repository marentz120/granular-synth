#include "granular/engine/granular_layer.hpp"
#include "gs/test/RtGuard.h"
#include <array>
#include <cmath>
#include <iostream>
#include <limits>
#include <span>

namespace {
using namespace granular::core;
int fail(const char* message) { std::cerr << message << '\n'; return 1; }
bool near(float a, float b, float tolerance = 1.0e-5F) noexcept {
    return std::abs(a - b) <= tolerance;
}

int test_granular_note_release_and_capacity() {
    const std::array<float, 5> pcm{1, 1, 1, 1, 1};
    const std::array<float, 3> window{1, 1, 1};
    const auto sample = SampleBufferView::create(
        {std::span<const float>{pcm}, std::span<const float>{}}, 1U, FrameCount{pcm.size()});
    const auto envelope = EnvelopeParameters::create(0U, 0U, 1.0F, 2U);
    if (!sample || !envelope) return fail("granular layer fixtures failed");

    std::array<GrainState, 8> grain_storage{};
    auto voice = GranularVoice::create(
        *sample, grain_storage, window, 0U, pcm.size(), 8U, 1U, 0.0, 0.0, 0.0);
    if (!voice) return fail("granular voice preparation failed");
    std::array<GranularVoice, 1> voices{*voice};
    auto layer = GranularLayer::create(voices);
    if (!layer || !layer->note_on(60U, *envelope, 0.0))
        return fail("granular note-on failed");
    if (layer->note_on(64U, *envelope, 0.0) || layer->rejected_note_count() != 1U)
        return fail("granular layer did not enforce caller voice capacity");

    std::array<float, 2> left{};
    std::array<float, 2> right{};
    if (!layer->render_add(left, right)
        || !near(left[0], 1.0F) || !near(left[1], 2.0F))
        return fail("granular note render did not accumulate expected grain overlap");
    layer->note_off(60U);

    left.fill(0.0F);
    right.fill(0.0F);
    if (!layer->render_add(left, right)
        || !near(left[0], 1.0F) || !near(left[1], 0.0F)
        || layer->active_voice_count() != 0U)
        return fail("granular note release did not stop spawning and fade out");
    return 0;
}

int test_note_off_is_note_specific() {
    const std::array<float, 4> pcm{1, 1, 1, 1};
    const std::array<float, 2> window{1, 1};
    const auto sample = SampleBufferView::create(
        {std::span<const float>{pcm}, std::span<const float>{}}, 1U, FrameCount{pcm.size()});
    const auto envelope = EnvelopeParameters::create(0U, 0U, 1.0F, 0U);
    if (!sample || !envelope) return fail("note-specific fixtures failed");
    std::array<GrainState, 4> grains_a{};
    std::array<GrainState, 4> grains_b{};
    auto voice_a = GranularVoice::create(*sample, grains_a, window, 0U, pcm.size(), 4U, 1U, 0, 0, 0);
    auto voice_b = GranularVoice::create(*sample, grains_b, window, 0U, pcm.size(), 4U, 1U, 0, 0, 0);
    if (!voice_a || !voice_b) return fail("granular voice setup failed");
    std::array<GranularVoice, 2> voices{*voice_a, *voice_b};
    auto layer = GranularLayer::create(voices);
    if (!layer || !layer->note_on(60U, *envelope, 0.0) || !layer->note_on(61U, *envelope, 0.0))
        return fail("two granular voices failed to start");
    layer->note_off(60U);
    if (layer->active_voice_count() != 2U)
        return fail("note-off changed active voice count before render");
    std::array<float, 1> left{};
    std::array<float, 1> right{};
    if (!layer->render_add(left, right) || !near(left[0], 1.0F))
        return fail("note-off did not affect only the matching granular voice");
    return 0;
}

int test_per_note_pitch_increments_are_independent() {
    const std::array<float, 6> pcm{1, 2, 3, 4, 5, 6};
    const std::array<float, 3> window{1, 1, 1};
    const auto sample = SampleBufferView::create(
        {std::span<const float>{pcm}, std::span<const float>{}}, 1U, FrameCount{pcm.size()});
    const auto envelope = EnvelopeParameters::create(0U, 0U, 1.0F, 0U);
    if (!sample || !envelope) return fail("per-note pitch fixtures failed");

    std::array<GrainState, 4> grains_a{};
    std::array<GrainState, 4> grains_b{};
    auto voice_a = GranularVoice::create(*sample, grains_a, window, 0U, pcm.size(), 3U, 3U, 0, 0, 1.0);
    auto voice_b = GranularVoice::create(*sample, grains_b, window, 0U, pcm.size(), 3U, 3U, 0, 0, 1.0);
    if (!voice_a || !voice_b) return fail("per-note pitch voice preparation failed");
    std::array<GranularVoice, 2> voices{*voice_a, *voice_b};
    auto layer = GranularLayer::create(voices);
    if (!layer
        || !layer->note_on(60U, *envelope, 1.0)
        || !layer->note_on(72U, *envelope, 2.0))
        return fail("per-note pitch layer activation failed");

    std::array<float, 3> left{};
    std::array<float, 3> right{};
    if (!layer->render_add(left, right))
        return fail("per-note pitch render failed");
    const std::array<float, 3> expected{2.0F, 5.0F, 8.0F};
    for (std::size_t frame = 0U; frame < expected.size(); ++frame) {
        if (!near(left[frame], expected[frame]) || !near(right[frame], expected[frame]))
            return fail("voices did not retain independent per-note playback increments");
    }
    return 0;
}

int test_non_finite_pitch_increment_is_rejected() {
    const std::array<float, 4> pcm{1, 2, 3, 4};
    const std::array<float, 2> window{1, 1};
    const auto sample = SampleBufferView::create(
        {std::span<const float>{pcm}, std::span<const float>{}}, 1U, FrameCount{pcm.size()});
    const auto envelope = EnvelopeParameters::create(0U, 0U, 1.0F, 0U);
    if (!sample || !envelope) return fail("invalid pitch fixtures failed");
    std::array<GrainState, 2> grains{};
    auto voice = GranularVoice::create(*sample, grains, window, 0U, pcm.size(), 2U, 2U, 0, 0, 1.0);
    if (!voice) return fail("invalid pitch voice preparation failed");
    std::array<GranularVoice, 1> voices{*voice};
    auto layer = GranularLayer::create(voices);
    if (!layer) return fail("invalid pitch layer preparation failed");
    const double invalid = std::numeric_limits<double>::quiet_NaN();
    if (layer->note_on(60U, *envelope, invalid)
        || layer->active_voice_count() != 0U
        || layer->rejected_note_count() != 1U)
        return fail("non-finite per-note playback increment was not rejected safely");
    return 0;
}

int test_rt_guard() {
    const std::array<float, 4> pcm{1, 1, 1, 1};
    const std::array<float, 2> window{1, 1};
    const auto sample = SampleBufferView::create(
        {std::span<const float>{pcm}, std::span<const float>{}}, 1U, FrameCount{pcm.size()});
    const auto envelope = EnvelopeParameters::create(0U, 0U, 1.0F, 2U);
    if (!sample || !envelope) return fail("RT fixture setup failed");
    std::array<GrainState, 4> storage{};
    auto voice = GranularVoice::create(*sample, storage, window, 0U, pcm.size(), 4U, 1U, 0, 0, 0);
    if (!voice) return fail("RT voice setup failed");
    std::array<GranularVoice, 1> voices{*voice};
    auto layer = GranularLayer::create(voices);
    if (!layer || !layer->note_on(60U, *envelope, 0.0))
        return fail("RT note-on failed");
    std::array<float, 8> left{};
    std::array<float, 8> right{};
    gs::test::resetRealtimeViolations();
    {
        gs::test::RealtimeSectionGuard guard;
        if (!layer->render_add(left, right))
            return fail("guarded granular layer render failed");
        layer->note_off(60U);
        if (!layer->render_add(left, right))
            return fail("guarded granular release render failed");
    }
    if (gs::test::realtimeViolationCount() != 0U)
        return fail("granular layer triggered selected allocation/deallocation guard");
    return 0;
}

} // namespace

int main() {
    if (test_granular_note_release_and_capacity() != 0
        || test_note_off_is_note_specific() != 0
        || test_per_note_pitch_increments_are_independent() != 0
        || test_non_finite_pitch_increment_is_rejected() != 0
        || test_rt_guard() != 0)
        return 1;
    std::cout << "Granular layer tests passed\n";
    return 0;
}
