#include "granular/engine/sampler_playback_cursor.hpp"
#include <array>
#include <cmath>
#include <iostream>
#include <span>

namespace {
using granular::core::FrameCount;
using granular::core::SampleBufferView;
using granular::core::SamplerPlaybackCursor;
using granular::core::SamplerPlaybackMode;

int fail(const char* message) { std::cerr << message << '\n'; return 1; }
bool near(float a, float b, float tolerance = 1.0e-5F) noexcept {
    return std::abs(a - b) <= tolerance;
}
std::optional<SampleBufferView> mono_sample(const std::array<float, 6>& samples) {
    return SampleBufferView::create(
        {std::span<const float>{samples}, std::span<const float>{}}, 1U, FrameCount{samples.size()});
}

int test_forward_reverse_one_shot() {
    const std::array<float, 6> pcm{0, 1, 2, 3, 4, 5};
    const auto sample = mono_sample(pcm);
    if (!sample) return fail("mono fixture failed");
    auto forward = SamplerPlaybackCursor::create(*sample, 1U, 5U, 1.0, 1.0);
    auto reverse = SamplerPlaybackCursor::create(*sample, 1U, 5U, 4.0, -1.0);
    if (!forward || !reverse) return fail("one-shot cursor creation failed");
    for (const float expected : {1.0F, 2.0F, 3.0F, 4.0F}) {
        float l=0, r=0;
        if (!forward->next_frame(l,r) || !near(l,expected) || !near(r,expected))
            return fail("forward one-shot output mismatch");
    }
    for (const float expected : {4.0F, 3.0F, 2.0F, 1.0F}) {
        float l=0, r=0;
        if (!reverse->next_frame(l,r) || !near(l,expected))
            return fail("reverse one-shot output mismatch");
    }
    if (forward->is_active() || reverse->is_active())
        return fail("one-shot cursor did not stop at crop boundary");
    return 0;
}

int test_fractional_increment_and_crop() {
    const std::array<float, 6> pcm{99, 98, 0, 1, 2, 77};
    const auto sample = mono_sample(pcm);
    if (!sample) return fail("fractional fixture failed");
    auto cursor = SamplerPlaybackCursor::create(*sample, 2U, 5U, 2.0, 0.5);
    if (!cursor) return fail("fractional cursor creation failed");
    for (const float expected : {0.0F, 0.5F, 1.0F, 1.5F, 2.0F}) {
        float l=0, r=0;
        if (!cursor->next_frame(l,r) || !near(l,expected))
            return fail("fractional playback or crop-bounded interpolation mismatch");
    }
    return 0;
}

int test_wrap_forward_and_reverse() {
    const std::array<float, 6> pcm{99, 1, 2, 3, 4, 88};
    const auto sample = mono_sample(pcm);
    if (!sample) return fail("wrap fixture failed");
    auto forward = SamplerPlaybackCursor::create_looping(
        *sample, 1U, 5U, 1U, 4U, 3.0, 1.0, SamplerPlaybackMode::Wrap);
    auto reverse = SamplerPlaybackCursor::create_looping(
        *sample, 1U, 5U, 1U, 4U, 1.0, -1.0, SamplerPlaybackMode::Wrap);
    if (!forward || !reverse) return fail("wrap cursor creation failed");
    for (const float expected : {3.0F, 1.0F, 2.0F, 3.0F, 1.0F}) {
        float l=0, r=0;
        if (!forward->next_frame(l,r) || !near(l,expected))
            return fail("forward wrap sequence mismatch");
    }
    for (const float expected : {1.0F, 3.0F, 2.0F, 1.0F, 3.0F}) {
        float l=0, r=0;
        if (!reverse->next_frame(l,r) || !near(l,expected))
            return fail("reverse wrap sequence mismatch");
    }
    return 0;
}

int test_bounce_forward_and_reverse() {
    const std::array<float, 6> pcm{99, 1, 2, 3, 4, 88};
    const auto sample = mono_sample(pcm);
    if (!sample) return fail("bounce fixture failed");
    auto forward = SamplerPlaybackCursor::create_looping(
        *sample, 1U, 5U, 1U, 4U, 1.0, 1.0, SamplerPlaybackMode::Bounce);
    auto reverse = SamplerPlaybackCursor::create_looping(
        *sample, 1U, 5U, 1U, 4U, 3.0, -1.0, SamplerPlaybackMode::Bounce);
    if (!forward || !reverse) return fail("bounce cursor creation failed");
    for (const float expected : {1.0F, 2.0F, 3.0F, 2.0F, 1.0F, 2.0F}) {
        float l=0, r=0;
        if (!forward->next_frame(l,r) || !near(l,expected))
            return fail("forward bounce sequence mismatch");
    }
    for (const float expected : {3.0F, 2.0F, 1.0F, 2.0F, 3.0F, 2.0F}) {
        float l=0, r=0;
        if (!reverse->next_frame(l,r) || !near(l,expected))
            return fail("reverse bounce sequence mismatch");
    }
    return 0;
}


int test_loop_release_off_exits_at_next_boundary() {
    const std::array<float, 6> pcm{0, 1, 2, 3, 4, 5};
    const auto sample = mono_sample(pcm);
    if (!sample) return fail("Loop Release OFF sample fixture failed");
    auto cursor = SamplerPlaybackCursor::create_looping(
        *sample, 0U, 6U, 1U, 4U, 2.0, 1.0, SamplerPlaybackMode::Wrap);
    if (!cursor) return fail("Loop Release OFF cursor creation failed");
    float left = 0.0F;
    float right = 0.0F;
    if (!cursor->next_frame(left, right) || !near(left, 2.0F)
        || !cursor->next_frame(left, right) || !near(left, 3.0F))
        return fail("Loop Release OFF pre-release sequence mismatch");
    cursor->note_off(false);
    const std::array<float, 5> expected{1, 2, 3, 4, 5};
    for (std::size_t i = 0U; i < expected.size(); ++i) {
        if (!cursor->next_frame(left, right) || !near(left, expected[i]))
            return fail("Loop Release OFF did not exit at the next valid boundary");
    }
    if (cursor->is_looping() || cursor->is_active())
        return fail("Loop Release OFF cursor did not finish after Stop");
    return 0;
}

int test_loop_release_on_waits_for_release_complete() {
    const std::array<float, 6> pcm{0, 1, 2, 3, 4, 5};
    const auto sample = mono_sample(pcm);
    if (!sample) return fail("Loop Release ON sample fixture failed");
    auto cursor = SamplerPlaybackCursor::create_looping(
        *sample, 0U, 6U, 1U, 4U, 2.0, 1.0, SamplerPlaybackMode::Wrap);
    if (!cursor) return fail("Loop Release ON cursor creation failed");
    float left = 0.0F;
    float right = 0.0F;
    (void)cursor->next_frame(left, right);
    (void)cursor->next_frame(left, right);
    cursor->note_off(true);
    if (!cursor->next_frame(left, right) || !near(left, 1.0F)
        || !cursor->next_frame(left, right) || !near(left, 2.0F)
        || !cursor->is_looping())
        return fail("Loop Release ON exited before release completion");
    cursor->release_complete();
    if (!cursor->next_frame(left, right) || !near(left, 3.0F) || cursor->is_looping())
        return fail("Loop Release ON did not exit at the next loop boundary");
    if (!cursor->next_frame(left, right) || !near(left, 4.0F)
        || !cursor->next_frame(left, right) || !near(left, 5.0F))
        return fail("Loop Release ON did not continue toward Stop");
    return 0;
}


int test_loop_release_reverse_bounce_non_unit_increment() {
    const std::array<float, 6> pcm{0, 1, 2, 3, 4, 5};
    const auto sample = mono_sample(pcm);
    if (!sample) return fail("reverse Bounce Release sample fixture failed");

    for (const bool release_enabled : {false, true}) {
        auto cursor = SamplerPlaybackCursor::create_looping(
            *sample, 0U, 6U, 1U, 4U, 2.0, -2.0, SamplerPlaybackMode::Bounce);
        if (!cursor) return fail("reverse Bounce Release cursor creation failed");
        cursor->note_off(release_enabled);
        if (release_enabled)
            cursor->release_complete();

        float left = 0.0F;
        float right = 0.0F;
        if (!cursor->next_frame(left, right) || !near(left, 2.0F))
            return fail("reverse Bounce Release initial frame mismatch");
        if (cursor->is_looping())
            return fail("reverse Bounce Release did not leave the loop at the boundary");
        if (!cursor->next_frame(left, right) || !near(left, 0.0F))
            return fail("reverse Bounce Release did not preserve the boundary overshoot");
        if (cursor->is_active())
            return fail("reverse Bounce Release did not stop at the crop boundary");
    }
    return 0;
}

int test_loop_release_reverse_wrap_non_unit_increment() {
    const std::array<float, 6> pcm{0, 1, 2, 3, 4, 5};
    const auto sample = mono_sample(pcm);
    if (!sample) return fail("reverse Wrap Release sample fixture failed");

    for (const bool release_enabled : {false, true}) {
        auto cursor = SamplerPlaybackCursor::create_looping(
            *sample, 0U, 6U, 1U, 4U, 2.0, -2.0, SamplerPlaybackMode::Wrap);
        if (!cursor) return fail("reverse Wrap Release cursor creation failed");
        cursor->note_off(release_enabled);
        if (release_enabled)
            cursor->release_complete();

        float left = 0.0F;
        float right = 0.0F;
        if (!cursor->next_frame(left, right) || !near(left, 2.0F)
            || cursor->is_looping())
            return fail("reverse Wrap Release did not exit at the reverse boundary");
        if (!cursor->next_frame(left, right) || !near(left, 0.0F)
            || cursor->is_active())
            return fail("reverse Wrap Release did not preserve overshoot to crop Stop");
    }
    return 0;
}

int test_loop_release_forward_bounce_non_unit_increment() {
    const std::array<float, 6> pcm{0, 1, 2, 3, 4, 5};
    const auto sample = mono_sample(pcm);
    if (!sample) return fail("forward Bounce Release sample fixture failed");

    for (const bool release_enabled : {false, true}) {
        auto cursor = SamplerPlaybackCursor::create_looping(
            *sample, 0U, 6U, 1U, 4U, 2.0, 2.0, SamplerPlaybackMode::Bounce);
        if (!cursor) return fail("forward Bounce Release cursor creation failed");
        cursor->note_off(release_enabled);
        if (release_enabled)
            cursor->release_complete();

        float left = 0.0F;
        float right = 0.0F;
        if (!cursor->next_frame(left, right) || !near(left, 2.0F)
            || cursor->is_looping())
            return fail("forward Bounce Release did not exit at the forward boundary");
        if (!cursor->next_frame(left, right) || !near(left, 4.0F))
            return fail("forward Bounce Release did not preserve overshoot toward Stop");
        if (cursor->is_active())
            return fail("forward Bounce Release did not stop at crop Stop after the non-unit step");
    }
    return 0;
}

int test_loop_release_forward_wrap_non_unit_increment() {
    const std::array<float, 6> pcm{0, 1, 2, 3, 4, 5};
    const auto sample = mono_sample(pcm);
    if (!sample) return fail("forward Wrap Release sample fixture failed");

    for (const bool release_enabled : {false, true}) {
        auto cursor = SamplerPlaybackCursor::create_looping(
            *sample, 0U, 6U, 1U, 4U, 2.0, 2.0, SamplerPlaybackMode::Wrap);
        if (!cursor) return fail("forward Wrap Release cursor creation failed");
        cursor->note_off(release_enabled);
        if (release_enabled)
            cursor->release_complete();

        float left = 0.0F;
        float right = 0.0F;
        if (!cursor->next_frame(left, right) || !near(left, 2.0F)
            || cursor->is_looping())
            return fail("forward Wrap Release did not exit at the forward boundary");
        if (!cursor->next_frame(left, right) || !near(left, 4.0F)
            || cursor->is_active())
            return fail("forward Wrap Release did not preserve overshoot to crop Stop");
    }
    return 0;
}

int test_loop_release_reverse_bounce_reflected_half_non_unit_increment() {
    const std::array<float, 6> pcm{0, 1, 2, 3, 4, 5};
    const auto sample = mono_sample(pcm);
    if (!sample) return fail("reverse reflected Bounce Release sample fixture failed");

    for (const bool release_enabled : {false, true}) {
        auto cursor = SamplerPlaybackCursor::create_looping(
            *sample, 0U, 6U, 1U, 4U, 3.5, -2.0, SamplerPlaybackMode::Bounce);
        if (!cursor) return fail("reverse reflected Bounce Release cursor creation failed");
        cursor->note_off(release_enabled);
        if (release_enabled)
            cursor->release_complete();

        float left = 0.0F;
        float right = 0.0F;
        if (!cursor->next_frame(left, right) || !near(left, 2.625F))
            return fail("reverse reflected Bounce Release initial frame mismatch");
        if (cursor->is_looping())
            return fail("reverse reflected Bounce Release did not exit at the reverse boundary");
        if (!cursor->next_frame(left, right) || !near(left, 1.5F))
            return fail("reverse reflected Bounce Release did not preserve overshoot");
        if (cursor->is_active())
            return fail("reverse reflected Bounce Release did not stop at the crop boundary");
    }
    return 0;
}

int test_invalid_loop_ranges() {
    const std::array<float, 6> pcm{0, 1, 2, 3, 4, 5};
    const auto sample = mono_sample(pcm);
    if (!sample) return fail("invalid-loop fixture failed");
    if (SamplerPlaybackCursor::create_looping(
            *sample, 1U, 5U, 0U, 4U, 1.0, 1.0, SamplerPlaybackMode::Wrap)
        || SamplerPlaybackCursor::create_looping(
            *sample, 1U, 5U, 3U, 3U, 3.0, 1.0, SamplerPlaybackMode::Wrap)
        || SamplerPlaybackCursor::create_looping(
            *sample, 1U, 5U, 1U, 6U, 1.0, 1.0, SamplerPlaybackMode::Wrap)
        || SamplerPlaybackCursor::create_looping(
            *sample, 1U, 5U, 1U, 4U, 1.0, 1.0, SamplerPlaybackMode::OneShot))
        return fail("invalid loop range or mode was accepted");
    return 0;
}
} // namespace

int main() {
    if (test_forward_reverse_one_shot() != 0 || test_fractional_increment_and_crop() != 0
        || test_wrap_forward_and_reverse() != 0 || test_bounce_forward_and_reverse() != 0
        || test_loop_release_off_exits_at_next_boundary() != 0
        || test_loop_release_on_waits_for_release_complete() != 0
        || test_loop_release_reverse_bounce_non_unit_increment() != 0
        || test_loop_release_reverse_wrap_non_unit_increment() != 0
        || test_loop_release_forward_bounce_non_unit_increment() != 0
        || test_loop_release_forward_wrap_non_unit_increment() != 0
        || test_loop_release_reverse_bounce_reflected_half_non_unit_increment() != 0
        || test_invalid_loop_ranges() != 0)
        return 1;
    std::cout << "Sampler loop playback tests passed\n";
    return 0;
}
