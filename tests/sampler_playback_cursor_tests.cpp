#include "granular/engine/sampler_playback_cursor.hpp"
#include <array>
#include <cmath>
#include <iostream>
#include <limits>
#include <span>

namespace {
using granular::core::FrameCount;
using granular::core::SampleBufferView;
using granular::core::SamplerPlaybackCursor;

int fail(const char* message) { std::cerr << message << '\n'; return 1; }
bool near(float a, float b, float tolerance = 1.0e-5F) noexcept {
    return std::abs(a - b) <= tolerance;
}

std::optional<SampleBufferView> mono_sample(const std::array<float, 5>& samples) {
    return SampleBufferView::create(
        {std::span<const float>{samples}, std::span<const float>{}},
        1U, FrameCount{samples.size()});
}

int test_forward_one_shot() {
    const std::array<float, 5> pcm{0.0F, 1.0F, 2.0F, 3.0F, 4.0F};
    const auto sample = mono_sample(pcm);
    if (!sample) return fail("mono sample fixture failed");
    auto cursor = SamplerPlaybackCursor::create(*sample, 1U, 4U, 1.0, 1.0);
    if (!cursor) return fail("forward sampler cursor was rejected");
    const std::array<float, 3> expected{1.0F, 2.0F, 3.0F};
    for (const float value : expected) {
        float left = -1.0F;
        float right = -1.0F;
        if (!cursor->next_frame(left, right) || !near(left, value) || !near(right, value))
            return fail("forward sampler output or mono centering was incorrect");
    }
    float left = 1.0F;
    float right = 1.0F;
    if (cursor->is_active() || cursor->next_frame(left, right)
        || left != 0.0F || right != 0.0F)
        return fail("forward one-shot did not stop at the exclusive crop boundary");
    return 0;
}

int test_reverse_one_shot() {
    const std::array<float, 5> pcm{0.0F, 1.0F, 2.0F, 3.0F, 4.0F};
    const auto sample = mono_sample(pcm);
    if (!sample) return fail("reverse sample fixture failed");
    auto cursor = SamplerPlaybackCursor::create(*sample, 1U, 4U, 3.0, -1.0);
    if (!cursor) return fail("reverse sampler cursor was rejected");
    const std::array<float, 3> expected{3.0F, 2.0F, 1.0F};
    for (const float value : expected) {
        float left = 0.0F;
        float right = 0.0F;
        if (!cursor->next_frame(left, right) || !near(left, value))
            return fail("reverse sampler output was incorrect");
    }
    if (cursor->is_active())
        return fail("reverse one-shot remained active below crop start");
    return 0;
}

int test_fractional_pitch_increment() {
    const std::array<float, 5> pcm{0.0F, 1.0F, 2.0F, 3.0F, 4.0F};
    const auto sample = mono_sample(pcm);
    if (!sample) return fail("fractional sample fixture failed");
    auto cursor = SamplerPlaybackCursor::create(*sample, 0U, 5U, 0.0, 0.5);
    if (!cursor) return fail("fractional sampler cursor was rejected");
    const std::array<float, 5> expected{0.0F, 0.5F, 1.0F, 1.5F, 2.0F};
    for (const float value : expected) {
        float left = 0.0F;
        float right = 0.0F;
        if (!cursor->next_frame(left, right) || !near(left, value))
            return fail("fractional playback increment was not interpolated correctly");
    }
    return 0;
}

int test_stereo_and_crop_bounds() {
    const std::array<float, 5> left_pcm{100.0F, 101.0F, 2.0F, 3.0F, 200.0F};
    const std::array<float, 5> right_pcm{-100.0F, -101.0F, 4.0F, 5.0F, -200.0F};
    const auto sample = SampleBufferView::create(
        {std::span<const float>{left_pcm}, std::span<const float>{right_pcm}},
        2U, FrameCount{5U});
    if (!sample) return fail("stereo sample fixture failed");
    auto cursor = SamplerPlaybackCursor::create(*sample, 2U, 4U, 2.5, 0.5);
    if (!cursor) return fail("cropped stereo sampler cursor was rejected");
    float left = 0.0F;
    float right = 0.0F;
    if (!cursor->next_frame(left, right) || !near(left, 2.5F) || !near(right, 4.5F))
        return fail("stereo crop interpolation read outside the crop or mixed channels");
    return 0;
}

int test_invalid_cursor_arguments() {
    const std::array<float, 5> pcm{0.0F, 1.0F, 2.0F, 3.0F, 4.0F};
    const auto sample = mono_sample(pcm);
    if (!sample) return fail("invalid-cursor fixture failed");
    if (SamplerPlaybackCursor::create(*sample, 3U, 3U, 3.0, 1.0)
        || SamplerPlaybackCursor::create(*sample, 0U, 6U, 0.0, 1.0)
        || SamplerPlaybackCursor::create(*sample, 0U, 5U, -1.0, 1.0)
        || SamplerPlaybackCursor::create(*sample, 0U, 5U, 0.0, 0.0)
        || SamplerPlaybackCursor::create(*sample, 0U, 5U, 0.0, std::numeric_limits<double>::infinity()))
        return fail("invalid sampler cursor arguments were accepted");
    return 0;
}
} // namespace

int main() {
    if (test_forward_one_shot() != 0 || test_reverse_one_shot() != 0
        || test_fractional_pitch_increment() != 0 || test_stereo_and_crop_bounds() != 0
        || test_invalid_cursor_arguments() != 0)
        return 1;
    std::cout << "Sampler playback cursor tests passed\n";
    return 0;
}
