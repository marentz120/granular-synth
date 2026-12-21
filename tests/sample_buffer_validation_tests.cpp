#include "granular/core/sample_buffer_validation.hpp"

#include <array>
#include <cmath>
#include <iostream>
#include <limits>
#include <span>

namespace
{
using namespace granular::core;

int fail(const char* message)
{
    std::cerr << message << '\n';
    return 1;
}

int test_valid_mono_and_stereo()
{
    const std::array<float, 4> mono_pcm{0.0F, -0.5F, 0.5F, 1.0F};
    const auto mono = SampleBufferView::create(
        {std::span<const float>{mono_pcm}, std::span<const float>{}},
        1U,
        FrameCount{mono_pcm.size()});
    if (!mono || !validate_sample_pcm(*mono).is_valid())
        return fail("finite mono PCM was rejected");

    const std::array<float, 3> left{0.0F, 0.25F, -0.25F};
    const std::array<float, 3> right{1.0F, -1.0F, 0.0F};
    const auto stereo = SampleBufferView::create(
        {std::span<const float>{left}, std::span<const float>{right}},
        2U,
        FrameCount{left.size()});
    if (!stereo || !validate_sample_pcm(*stereo).is_valid())
        return fail("finite stereo PCM was rejected");

    return 0;
}

int test_reports_first_non_finite_mono_sample()
{
    const std::array<float, 4> pcm{
        0.0F,
        1.0F,
        std::numeric_limits<float>::quiet_NaN(),
        std::numeric_limits<float>::infinity()
    };
    const auto sample = SampleBufferView::create(
        {std::span<const float>{pcm}, std::span<const float>{}},
        1U,
        FrameCount{pcm.size()});
    if (!sample)
        return fail("mono PCM fixture creation failed");

    const auto result = validate_sample_pcm(*sample);
    if (result.status != SamplePcmValidationStatus::NonFiniteSample
        || result.channel_index != 0U
        || result.frame_index != 2U)
        return fail("mono validation did not report the first non-finite sample");

    return 0;
}

int test_reports_positive_infinity_mono_sample()
{
    const std::array<float, 3> pcm{
        0.0F,
        std::numeric_limits<float>::infinity(),
        std::numeric_limits<float>::quiet_NaN()
    };
    const auto sample = SampleBufferView::create(
        {std::span<const float>{pcm}, std::span<const float>{}},
        1U,
        FrameCount{pcm.size()});
    if (!sample)
        return fail("positive-infinity mono fixture creation failed");

    const auto result = validate_sample_pcm(*sample);
    if (result.status != SamplePcmValidationStatus::NonFiniteSample
        || result.channel_index != 0U
        || result.frame_index != 1U)
        return fail("mono validation did not report positive infinity");

    return 0;
}

int test_reports_stereo_channel_and_frame()
{
    const std::array<float, 4> left{0.0F, 0.5F, -0.5F, 0.25F};
    const std::array<float, 4> right{
        0.0F,
        0.25F,
        -0.25F,
        -std::numeric_limits<float>::infinity()
    };
    const auto sample = SampleBufferView::create(
        {std::span<const float>{left}, std::span<const float>{right}},
        2U,
        FrameCount{left.size()});
    if (!sample)
        return fail("stereo PCM fixture creation failed");

    const auto result = validate_sample_pcm(*sample);
    if (result.status != SamplePcmValidationStatus::NonFiniteSample
        || result.channel_index != 1U
        || result.frame_index != 3U)
        return fail("stereo validation did not report the invalid channel/frame");

    return 0;
}
} // namespace

int main()
{
    if (test_valid_mono_and_stereo() != 0
        || test_reports_first_non_finite_mono_sample() != 0
        || test_reports_positive_infinity_mono_sample() != 0
        || test_reports_stereo_channel_and_frame() != 0)
        return 1;

    std::cout << "Sample PCM validation tests passed\n";
    return 0;
}
