#include "granular/engine/granular_voice.hpp"
#include "gs/test/RtGuard.h"
#include <array>
#include <cmath>
#include <limits>
#include <iostream>
#include <span>

namespace {
using granular::core::FrameCount;
using granular::core::GrainState;
using granular::core::GranularVoice;
using granular::core::SampleBufferView;

int fail(const char* message) { std::cerr << message << '\n'; return 1; }
bool near(float a, float b, float tolerance = 1.0e-5F) noexcept {
    return std::abs(a - b) <= tolerance;
}
std::optional<SampleBufferView> mono_sample(const std::array<float, 5>& pcm) {
    return SampleBufferView::create(
        {std::span<const float>{pcm}, std::span<const float>{}}, 1U, FrameCount{pcm.size()});
}

int test_single_grain_render() {
    const std::array<float, 5> pcm{1, 2, 3, 4, 5};
    const std::array<float, 3> window{1, 1, 1};
    std::array<GrainState, 2> grains{};
    const auto sample = mono_sample(pcm);
    if (!sample) return fail("mono sample fixture failed");
    auto voice = GranularVoice::create(
        *sample, grains, window, 0U, 5U, 3U, 4U, 0.0, 0.0, 1.0);
    if (!voice) return fail("granular voice creation failed");
    std::array<float, 3> left{};
    std::array<float, 3> right{};
    if (!voice->render_add(left, right))
        return fail("granular render rejected equal-sized output spans");
    for (std::size_t i = 0U; i < 3U; ++i) {
        const float expected = static_cast<float>(i + 1U);
        if (!near(left[i], expected) || !near(right[i], expected))
            return fail("single grain output did not match sample playback");
    }
    if (voice->active_grain_count() != 0U)
        return fail("grain did not retire at its declared duration");
    return 0;
}

int test_overlapping_grains_and_capacity_backpressure() {
    const std::array<float, 5> pcm{1, 2, 3, 4, 5};
    const std::array<float, 3> window{1, 1, 1};
    std::array<GrainState, 1> grains{};
    const auto sample = mono_sample(pcm);
    if (!sample) return fail("capacity fixture failed");
    auto voice = GranularVoice::create(
        *sample, grains, window, 0U, 5U, 3U, 1U, 0.0, 1.0, 0.0);
    if (!voice) return fail("capacity voice creation failed");
    std::array<float, 2> left{};
    std::array<float, 2> right{};
    if (!voice->render_add(left, right))
        return fail("capacity render failed");
    if (voice->dropped_spawn_count() != 1U)
        return fail("full grain storage did not deterministically drop one spawn");
    if (voice->active_grain_count() != 1U)
        return fail("grain capacity was exceeded or active grain was lost");
    return 0;
}

int test_stereo_and_window_shape() {
    const std::array<float, 5> left_pcm{1, 1, 1, 1, 1};
    const std::array<float, 5> right_pcm{2, 2, 2, 2, 2};
    const auto sample = SampleBufferView::create(
        {std::span<const float>{left_pcm}, std::span<const float>{right_pcm}},
        2U, FrameCount{5U});
    const std::array<float, 3> window{0, 1, 0};
    std::array<GrainState, 1> grains{};
    if (!sample) return fail("stereo sample fixture failed");
    auto voice = GranularVoice::create(
        *sample, grains, window, 0U, 5U, 3U, 4U, 0.0, 0.0, 0.0);
    if (!voice) return fail("stereo voice creation failed");
    std::array<float, 3> left{};
    std::array<float, 3> right{};
    if (!voice->render_add(left, right))
        return fail("stereo render failed");
    if (left[0] != 0.0F || left[1] != 1.0F || left[2] != 0.0F
        || right[0] != 0.0F || right[1] != 2.0F || right[2] != 0.0F)
        return fail("stereo channels or grain window were not applied independently");
    return 0;
}

int test_reset_and_rt_allocation_guard() {
    const std::array<float, 5> pcm{1, 2, 3, 4, 5};
    const std::array<float, 3> window{1, 1, 1};
    std::array<GrainState, 2> grains{};
    const auto sample = mono_sample(pcm);
    if (!sample) return fail("reset fixture failed");
    auto voice = GranularVoice::create(
        *sample, grains, window, 0U, 5U, 3U, 4U, 0.0, 0.0, 1.0);
    if (!voice) return fail("reset voice creation failed");
    std::array<float, 3> left{};
    std::array<float, 3> right{};
    gs::test::resetRealtimeViolations();
    {
        gs::test::RealtimeSectionGuard guard;
        if (!voice->render_add(left, right))
            return fail("guarded render failed");
    }
    if (gs::test::realtimeViolationCount() != 0U)
        return fail("granular render triggered selected allocation/deallocation guard");
    voice->reset();
    if (voice->active_grain_count() != 0U || voice->dropped_spawn_count() != 0U)
        return fail("granular reset did not clear runtime state");
    return 0;
}


int test_repeated_reset_render_lifecycle() {
    const std::array<float, 5> pcm{1, 2, 3, 4, 5};
    const std::array<float, 3> window{1, 1, 1};
    std::array<GrainState, 2> grains{};
    const auto sample = mono_sample(pcm);
    if (!sample) return fail("lifecycle stress sample fixture failed");
    auto voice = GranularVoice::create(
        *sample, grains, window, 0U, 5U, 3U, 2U, 0.0, 1.0, 1.0);
    if (!voice) return fail("lifecycle stress voice creation failed");

    constexpr std::size_t iterations = 1024U;
    const std::array<float, 3> expected{1.0F, 2.0F, 5.0F};
    for (std::size_t iteration = 0U; iteration < iterations; ++iteration) {
        voice->reset();
        std::array<float, 3> left{};
        std::array<float, 3> right{};
        gs::test::resetRealtimeViolations();
        {
            gs::test::RealtimeSectionGuard guard;
            if (!voice->render_add(left, right))
                return fail("lifecycle stress render failed");
        }
        if (gs::test::realtimeViolationCount() != 0U)
            return fail("repeated granular render triggered selected allocation/deallocation guard");
        if (voice->active_grain_count() > grains.size())
            return fail("repeated granular lifecycle exceeded caller-owned grain storage");
        for (std::size_t frame = 0U; frame < expected.size(); ++frame) {
            if (!near(left[frame], expected[frame]) || !near(right[frame], expected[frame]))
                return fail("repeated granular reset/render output was not deterministic");
        }
    }
    voice->reset();
    if (voice->active_grain_count() != 0U || voice->dropped_spawn_count() != 0U)
        return fail("final granular reset did not reclaim caller-owned runtime state");
    return 0;
}

int test_active_index_preserves_slot_order_after_reuse() {
    const std::array<float, 3> pcm{1.0e20F, -1.0e20F, 3.0F};
    const auto sample = SampleBufferView::create(
        {std::span<const float>{pcm}, std::span<const float>{}},
        1U,
        FrameCount{pcm.size()});
    const std::array<float, 1> window{1.0F};
    std::array<GrainState, 3> grains{};
    if (!sample) return fail("active-index sample fixture failed");

    auto voice = GranularVoice::create(
        *sample, grains, window, 0U, pcm.size(), 3U, 1U, 0.0, 1.0, 0.0);
    if (!voice) return fail("active-index voice preparation failed");

    std::array<float, 4> left{};
    std::array<float, 4> right{};
    if (!voice->render_add(left, right))
        return fail("active-index render failed");

    // At frame 3 slot 0 has been reused while slots 1 and 2 remain active.
    // Ascending slot order must preserve the legacy sum: (1e20 + -1e20) + 3 = 3.
    if (!near(left[3], 3.0F) || !near(right[3], 3.0F))
        return fail("active-grain traversal changed the legacy storage-order sum");
    if (voice->active_grain_count() != 2U || voice->dropped_spawn_count() != 0U)
        return fail("active-index bookkeeping lost or dropped a reused grain");

    voice->reset();
    if (voice->active_grain_count() != 0U
        || grains[0].active || grains[1].active || grains[2].active)
        return fail("active-index reset did not clear all linked grains");
    return 0;
}

int test_reverse_playback_fractional_wrap_boundaries() {
    const std::array<float, 8> pcm{0, 1, 2, 3, 4, 5, 6, 7};
    const std::array<float, 4> window{1, 1, 1, 1};
    std::array<GrainState, 8> grains{};
    const auto sample = SampleBufferView::create(
        {std::span<const float>{pcm}, std::span<const float>{}},
        1U, FrameCount{pcm.size()});
    if (!sample) return fail("reverse-playback sample fixture failed");
    auto voice = GranularVoice::create(
        *sample, grains, window, 0U, pcm.size(), 4U, 1U, 0.3, -0.1, -0.1);
    if (!voice) return fail("reverse-playback voice preparation failed");
    std::array<float, 8> left{};
    std::array<float, 8> right{};
    if (!voice->render_add(left, right))
        return fail("reverse-playback render failed");
    for (std::size_t i = 0U; i < left.size(); ++i) {
        if (!std::isfinite(left[i]) || !std::isfinite(right[i]))
            return fail("reverse-playback produced a non-finite sample");
    }
    return 0;
}


int test_per_note_increment_validation_and_reset_fallback() {
    const std::array<float, 5> pcm{1, 2, 3, 4, 5};
    const std::array<float, 2> window{1, 1};
    const auto sample = mono_sample(pcm);
    const auto envelope = granular::core::EnvelopeParameters::create(0U, 0U, 1.0F, 0U);
    std::array<GrainState, 2> grains{};
    if (!sample || !envelope) return fail("per-note increment fixtures failed");

    auto voice = GranularVoice::create(
        *sample, grains, window, 0U, pcm.size(), 2U, 10U, 1.0, 0.0, 1.0);
    if (!voice) return fail("per-note increment voice creation failed");
    voice->stop();

    if (!voice->note_on(60U, *envelope, 2.0))
        return fail("finite per-note playback increment was rejected");
    voice->reset();
    std::array<float, 2> left{};
    std::array<float, 2> right{};
    if (!voice->render_add(left, right)
        || !near(left[0], 2.0F) || !near(left[1], 3.0F))
        return fail("reset did not restore the prepared playback increment fallback");

    voice->stop();
    const std::array<double, 3> invalid_increments{
        std::numeric_limits<double>::quiet_NaN(),
        std::numeric_limits<double>::infinity(),
        -std::numeric_limits<double>::infinity()};
    for (const double increment : invalid_increments) {
        if (voice->note_on(61U, *envelope, increment) || voice->is_active())
            return fail("non-finite per-note increment activated or consumed a voice");
    }

    if (!voice->note_on(62U, *envelope, 0.0))
        return fail("stationary per-note playback increment was rejected");
    left.fill(0.0F);
    right.fill(0.0F);
    if (!voice->render_add(left, right)
        || !near(left[0], 2.0F) || !near(left[1], 2.0F))
        return fail("zero per-note increment did not preserve a stationary grain");

    voice->note_off();
    std::array<float, 1> retirement_left{};
    std::array<float, 1> retirement_right{};
    if (!voice->render_add(retirement_left, retirement_right) || voice->is_active())
        return fail("released Granular voice did not become reusable");
    if (!voice->note_on(64U, *envelope, 0.5))
        return fail("retired Granular voice could not be reused with a new increment");
    left.fill(0.0F);
    right.fill(0.0F);
    if (!voice->render_add(left, right)
        || !near(left[0], 2.0F) || !near(left[1], 2.5F))
        return fail("reused Granular voice did not apply its new playback increment");
    voice->stop();

    std::array<GrainState, 2> reverse_grains{};
    auto reverse_voice = GranularVoice::create(
        *sample, reverse_grains, window, 0U, pcm.size(), 2U, 10U, 4.0, 0.0, 1.0);
    if (!reverse_voice)
        return fail("negative per-note voice preparation failed");
    reverse_voice->stop();
    if (!reverse_voice->note_on(63U, *envelope, -1.0))
        return fail("negative per-note playback increment was rejected");
    left.fill(0.0F);
    right.fill(0.0F);
    if (!reverse_voice->render_add(left, right)
        || !near(left[0], 5.0F) || !near(left[1], 4.0F))
        return fail("negative per-note increment did not render reverse playback");

    if (reverse_voice->note_on(64U, *envelope, 1.0))
        return fail("active voice accepted a second note-on and changed its increment");
    return 0;
}

int test_reverse_playback_nonzero_crop_repeated_wrap() {
    const std::array<float, 164> pcm = [] {
        std::array<float, 164> values{};
        for (std::size_t i = 0U; i < values.size(); ++i)
            values[i] = static_cast<float>(i);
        return values;
    }();
    const auto sample = SampleBufferView::create(
        {std::span<const float>{pcm}, std::span<const float>{}}, 1U, FrameCount{pcm.size()});
    const std::array<float, 1000> window = [] {
        std::array<float, 1000> values{};
        values.fill(1.0F);
        return values;
    }();
    std::array<GrainState, 2> grains{};
    if (!sample) return fail("non-zero crop reverse-wrap sample fixture failed");
    auto voice = GranularVoice::create(
        *sample, grains, window, 100U, 164U, 1000U, 100000U, 100.1, 0.0, -0.1);
    if (!voice) return fail("non-zero crop reverse-wrap voice preparation failed");
    voice->reset();
    std::array<float, 1000> left{};
    std::array<float, 1000> right{};
    if (!voice->render_add(left, right))
        return fail("non-zero crop reverse-wrap render failed");
    for (std::size_t i = 0U; i < left.size(); ++i) {
        if (!std::isfinite(left[i]) || !std::isfinite(right[i]))
            return fail("non-zero crop reverse-wrap produced non-finite output");
    }
    return 0;
}

int test_invalid_configuration() {
    const std::array<float, 5> pcm{1, 2, 3, 4, 5};
    const std::array<float, 3> window{0, 1, 0};
    std::array<GrainState, 1> grains{};
    const auto sample = mono_sample(pcm);
    if (!sample) return fail("invalid config fixture failed");
    const std::array<float, 2> bad_window{0, 2};
    if (GranularVoice::create(*sample, grains, window, 0U, 5U, 0U, 1U, 0, 0, 1)
        || GranularVoice::create(*sample, grains, window, 0U, 5U, 1U, 0U, 0, 0, 1)
        || GranularVoice::create(*sample, grains, window, 0U, 5U, 1U, 1U, 5, 0, 1)
        || GranularVoice::create(*sample, grains, bad_window, 0U, 5U, 1U, 1U, 0, 0, 1))
        return fail("invalid granular voice configuration was accepted");
    return 0;
}
} // namespace

int main() {
    if (test_single_grain_render() != 0
        || test_overlapping_grains_and_capacity_backpressure() != 0
        || test_stereo_and_window_shape() != 0
        || test_reset_and_rt_allocation_guard() != 0
        || test_repeated_reset_render_lifecycle() != 0
        || test_active_index_preserves_slot_order_after_reuse() != 0
        || test_reverse_playback_fractional_wrap_boundaries() != 0
        || test_reverse_playback_nonzero_crop_repeated_wrap() != 0
        || test_per_note_increment_validation_and_reset_fallback() != 0
        || test_invalid_configuration() != 0)
        return 1;
    std::cout << "Granular voice tests passed\n";
    return 0;
}
