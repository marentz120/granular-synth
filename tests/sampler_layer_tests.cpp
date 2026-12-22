#include "granular/engine/sampler_layer.hpp"
#include <array>
#include <cmath>
#include <iostream>
#include <span>
#include <vector>

namespace {
using namespace granular::core;

int fail(const char* message) { std::cerr << message << '\n'; return 1; }
bool near(float a, float b, float tolerance = 1.0e-5F) noexcept {
    return std::abs(a - b) <= tolerance;
}

int test_adsr_stages() {
    const auto parameters = EnvelopeParameters::create(2U, 2U, 0.5F, 2U);
    if (!parameters) return fail("ADSR parameter validation failed");
    AdsrEnvelope envelope;
    envelope.note_on(*parameters);
    if (!near(envelope.next_sample(), 0.5F)
        || !near(envelope.next_sample(), 1.0F)
        || !near(envelope.next_sample(), 0.75F)
        || !near(envelope.next_sample(), 0.5F)
        || envelope.stage() != EnvelopeStage::Sustain)
        return fail("ADSR attack/decay/sustain progression mismatch");
    envelope.note_off();
    if (!near(envelope.next_sample(), 0.25F)
        || !near(envelope.next_sample(), 0.0F)
        || envelope.is_active())
        return fail("ADSR release progression mismatch");
    return 0;
}

int test_sampler_layer_note_lifecycle_and_capacity() {
    const std::array<float, 4> pcm{1, 1, 1, 1};
    const auto sample = SampleBufferView::create(
        {std::span<const float>{pcm}, std::span<const float>{}}, 1U, FrameCount{pcm.size()});
    const auto envelope = EnvelopeParameters::create(0U, 0U, 1.0F, 2U);
    if (!sample || !envelope) return fail("sampler layer fixtures failed");
    auto cursor = SamplerPlaybackCursor::create(*sample, 0U, pcm.size(), 0.0, 1.0);
    if (!cursor) return fail("sampler cursor fixture failed");

    std::array<SamplerVoice, 1> voices{};
    auto layer = SamplerLayer::create(voices);
    if (!layer) return fail("sampler layer creation failed");
    if (!layer->note_on(60U, *cursor, *envelope))
        return fail("sampler layer rejected first note");
    if (layer->note_on(64U, *cursor, *envelope))
        return fail("sampler layer exceeded caller-supplied voice capacity");
    if (layer->rejected_note_count() != 1U || layer->active_voice_count() != 1U)
        return fail("sampler layer capacity accounting mismatch");

    std::array<float, 2> left{};
    std::array<float, 2> right{};
    if (!layer->render_add(left, right)
        || !near(left[0], 1.0F) || !near(left[1], 1.0F))
        return fail("sampler layer did not render the active voice");
    layer->note_off(60U);

    left.fill(0.0F);
    right.fill(0.0F);
    if (!layer->render_add(left, right)
        || !near(left[0], 0.5F) || !near(left[1], 0.0F)
        || layer->active_voice_count() != 0U)
        return fail("sampler layer note-off/release lifecycle mismatch");
    return 0;
}

int test_note_off_matching_and_zero_release() {
    const std::array<float, 4> pcm{2, 2, 2, 2};
    const auto sample = SampleBufferView::create(
        {std::span<const float>{pcm}, std::span<const float>{}}, 1U, FrameCount{pcm.size()});
    const auto envelope = EnvelopeParameters::create(0U, 0U, 1.0F, 0U);
    if (!sample || !envelope) return fail("zero-release fixtures failed");
    auto cursor = SamplerPlaybackCursor::create(*sample, 0U, pcm.size(), 0.0, 1.0);
    if (!cursor) return fail("zero-release cursor fixture failed");
    std::array<SamplerVoice, 2> voices{};
    auto layer = SamplerLayer::create(voices);
    if (!layer || !layer->note_on(60U, *cursor, *envelope)
        || !layer->note_on(61U, *cursor, *envelope))
        return fail("two-voice sampler layer setup failed");
    layer->note_off(60U);
    if (layer->active_voice_count() != 2U)
        return fail("note-off deactivated voice before render");
    std::array<float, 1> left{};
    std::array<float, 1> right{};
    if (!layer->render_add(left, right) || !near(left[0], 2.0F))
        return fail("note-off did not affect only the matching note");
    return 0;
}


int test_release_completion_retires_voice_for_all_playback_modes() {
    const std::array<float, 16> pcm{
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
    const auto sample = SampleBufferView::create(
        {std::span<const float>{pcm}, std::span<const float>{}}, 1U, FrameCount{pcm.size()});
    const auto envelope = EnvelopeParameters::create(0U, 0U, 1.0F, 2U);
    if (!sample || !envelope) return fail("release-retirement fixtures failed");

    for (const auto mode : {SamplerPlaybackMode::OneShot,
                            SamplerPlaybackMode::Wrap,
                            SamplerPlaybackMode::Bounce}) {
        for (const bool loop_release : {false, true}) {
            std::optional<SamplerPlaybackCursor> cursor;
            if (mode == SamplerPlaybackMode::OneShot) {
                cursor = SamplerPlaybackCursor::create(*sample, 0U, pcm.size(), 0.0, 1.0);
            } else {
                cursor = SamplerPlaybackCursor::create_looping(
                    *sample, 0U, pcm.size(), 2U, 6U, 3.0, 1.0, mode);
            }
            if (!cursor) return fail("release-retirement cursor creation failed");

            std::array<SamplerVoice, 1> voices{};
            auto layer = SamplerLayer::create(voices);
            if (!layer || !layer->note_on(60U, *cursor, *envelope, loop_release))
                return fail("release-retirement voice start failed");
            if (loop_release) {
                std::array<float, 1> attack_left{};
                std::array<float, 1> attack_right{};
                if (!layer->render_add(attack_left, attack_right)
                    || !near(attack_left[0], mode == SamplerPlaybackMode::OneShot ? 0.0F : 3.0F)
                    || !near(attack_right[0], mode == SamplerPlaybackMode::OneShot ? 0.0F : 3.0F))
                    return fail("Loop Release sustain setup render failed");
            }
            layer->note_off(60U);

            std::array<float, 4> left{};
            std::array<float, 4> right{};
            if (!loop_release) {
                left[2] = 9.0F;
                left[3] = 9.0F;
                right[2] = 9.0F;
                right[3] = 9.0F;
            }
            const std::size_t render_frames = loop_release ? 2U : 4U;
            if (!layer->render_add(
                    std::span<float>{left.data(), render_frames},
                    std::span<float>{right.data(), render_frames}))
                return fail("release render failed");
            if (loop_release) {
                const float expected_first =
                    mode == SamplerPlaybackMode::OneShot ? 0.5F : 2.0F;
                if (!near(left[0], expected_first) || !near(left[1], 0.0F)
                    || !near(right[0], expected_first) || !near(right[1], 0.0F))
                    return fail("Loop Release did not render the loop during envelope release");
                if (layer->active_voice_count() != 0U)
                    return fail("Loop Release voice remained allocated after envelope Idle");
                if (!layer->note_on(62U, *cursor, *envelope, true))
                    return fail("Loop Release voice pool was not reusable after envelope Idle");
            } else {
                const float expected_first = mode == SamplerPlaybackMode::OneShot ? 0.0F : 1.5F;
                if (!near(left[0], expected_first) || !near(left[1], 0.0F)
                    || !near(right[0], expected_first) || !near(right[1], 0.0F))
                    return fail("Sampler voice did not render exactly the configured release frames");
                if (layer->active_voice_count() != 0U)
                    return fail("non-loop-release voice did not retire at release completion");
                if (!near(left[2], 9.0F) || !near(left[3], 9.0F)
                    || !near(right[2], 9.0F) || !near(right[3], 9.0F))
                    return fail("Sampler modified frames after release-completion retirement");
                if (!layer->note_on(62U, *cursor, *envelope, false))
                    return fail("released sampler voice was not reusable");
            }
        }
    }
    return 0;
}

int test_loop_release_layer_retires_at_envelope_idle_on_long_crop() {
    // A long one-shot crop with a short loop and short release reproduces the
    // starvation case: the voice must be reusable without waiting for crop end.
    std::vector<float> pcm(480000U, 9.0F);
    for (std::size_t frame = 1000U; frame < 1016U; ++frame)
        pcm[frame] = 2.0F;
    const auto sample = SampleBufferView::create(
        {std::span<const float>{pcm}, std::span<const float>{}}, 1U, FrameCount{pcm.size()});
    constexpr std::uint32_t release_frames = 64U;
    const auto envelope = EnvelopeParameters::create(0U, 0U, 1.0F, release_frames);
    if (!sample || !envelope) return fail("long-crop Loop Release fixtures failed");
    auto cursor = SamplerPlaybackCursor::create_looping(
        *sample, 0U, pcm.size(), 1000U, 1016U, 1000.0, 1.0, SamplerPlaybackMode::Wrap);
    if (!cursor) return fail("long-crop Loop Release cursor creation failed");
    std::array<SamplerVoice, 1> voices{};
    auto layer = SamplerLayer::create(voices);
    if (!layer || !layer->note_on(60U, *cursor, *envelope, true))
        return fail("long-crop Loop Release voice start failed");

    layer->note_off(60U);
    std::array<float, release_frames> left{};
    std::array<float, release_frames> right{};
    if (!layer->render_add(left, right))
        return fail("long-crop Loop Release render failed");

    bool heard_loop_during_release = false;
    for (std::size_t frame = 0U; frame < release_frames; ++frame) {
        if (left[frame] < 0.0F || left[frame] > 2.001F
            || right[frame] < 0.0F || right[frame] > 2.001F)
            return fail("Loop Release rendered the post-loop tail instead of loop PCM");
        heard_loop_during_release = heard_loop_during_release || left[frame] > 0.0F;
    }
    if (!heard_loop_during_release)
        return fail("Loop Release produced no loop audio during envelope release");
    if (layer->active_voice_count() != 0U)
        return fail("Loop Release voice was not reclaimed by release completion");
    if (!layer->note_on(62U, *cursor, *envelope, true))
        return fail("one-voice pool remained starved after Loop Release envelope Idle");
    return 0;
}


int test_loop_release_off_exits_at_boundary_and_plays_tail() {
    const std::array<float, 8> pcm{0, 1, 2, 3, 4, 5, 6, 7};
    const auto sample = SampleBufferView::create(
        {std::span<const float>{pcm}, std::span<const float>{}}, 1U, FrameCount{pcm.size()});
    const auto envelope = EnvelopeParameters::create(0U, 0U, 1.0F, 4U);
    if (!sample || !envelope) return fail("Loop Release OFF fixtures failed");
    auto cursor = SamplerPlaybackCursor::create_looping(
        *sample, 0U, pcm.size(), 1U, 4U, 2.0, 1.0, SamplerPlaybackMode::Wrap);
    if (!cursor) return fail("Loop Release OFF cursor creation failed");
    std::array<SamplerVoice, 1> voices{};
    auto layer = SamplerLayer::create(voices);
    if (!layer || !layer->note_on(60U, *cursor, *envelope, false))
        return fail("Loop Release OFF voice start failed");

    layer->note_off(60U);
    std::array<float, 4> left{};
    std::array<float, 4> right{};
    if (!layer->render_add(left, right)
        || !near(left[0], 1.5F) || !near(left[1], 1.5F)
        || !near(left[2], 1.0F) || !near(left[3], 0.0F))
        return fail("Loop Release OFF did not exit at the next boundary and play its tail");
    if (layer->active_voice_count() != 0U)
        return fail("Loop Release OFF voice did not retire at release completion");
    return 0;
}

int test_invalid_envelope_parameters() {
    if (EnvelopeParameters::create(0U, 0U, -0.1F, 0U)
        || EnvelopeParameters::create(0U, 0U, 1.1F, 0U)
        || EnvelopeParameters::create(0U, 0U, NAN, 0U))
        return fail("invalid ADSR sustain level was accepted");
    std::array<SamplerVoice, 0> empty{};
    if (SamplerLayer::create(std::span<SamplerVoice>{empty}))
        return fail("zero-capacity sampler layer was accepted");
    return 0;
}
} // namespace

int main() {
    if (test_adsr_stages() != 0
        || test_sampler_layer_note_lifecycle_and_capacity() != 0
        || test_note_off_matching_and_zero_release() != 0
        || test_release_completion_retires_voice_for_all_playback_modes() != 0
        || test_loop_release_layer_retires_at_envelope_idle_on_long_crop() != 0
        || test_loop_release_off_exits_at_boundary_and_plays_tail() != 0
        || test_invalid_envelope_parameters() != 0)
        return 1;
    std::cout << "Sampler layer tests passed\n";
    return 0;
}
