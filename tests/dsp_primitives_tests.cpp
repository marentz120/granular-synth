#include "granular/core/interpolation.hpp"
#include "granular/core/sample_buffer_view.hpp"
#include <array>
#include <cmath>
#include <iostream>
#include <span>
#include <limits>

namespace {
using granular::core::CubicHermiteInterpolator;
using granular::core::FrameCount;
using granular::core::SampleBufferView;

int fail(const char* message) { std::cerr << message << '\n'; return 1; }
bool near(float a, float b, float tolerance = 1.0e-5F) noexcept {
    return std::abs(a - b) <= tolerance;
}

int test_views() {
    const std::array<float, 4> left{0.0F, 1.0F, 2.0F, 3.0F};
    const std::array<float, 4> right{3.0F, 2.0F, 1.0F, 0.0F};
    const auto mono = SampleBufferView::create(
        {std::span<const float>{left}, std::span<const float>{}}, 1U, FrameCount{4U});
    const auto stereo = SampleBufferView::create(
        {std::span<const float>{left}, std::span<const float>{right}}, 2U, FrameCount{4U});
    if (!mono || mono->channel_count() != 1U || mono->frames() != FrameCount{4U}
        || !stereo || stereo->channel_count() != 2U || stereo->channel(1U)[0] != 3.0F)
        return fail("valid mono/stereo sample view was rejected or changed");
    return 0;
}

int test_invalid_views() {
    const std::array<float, 4> samples{0.0F, 1.0F, 2.0F, 3.0F};
    const std::array<float, 3> short_samples{0.0F, 1.0F, 2.0F};
    if (SampleBufferView::create({}, 0U, FrameCount{4U}))
        return fail("zero-channel sample view was accepted");
    if (SampleBufferView::create(
            {std::span<const float>{samples}, std::span<const float>{}}, 2U, FrameCount{4U}))
        return fail("stereo view with missing right channel was accepted");
    if (SampleBufferView::create(
            {std::span<const float>{short_samples}, std::span<const float>{}}, 1U, FrameCount{4U}))
        return fail("mismatched sample extent was accepted");
    if (SampleBufferView::create(
            {std::span<const float>{samples}, std::span<const float>{}}, 1U, FrameCount{0U}))
        return fail("empty sample asset was accepted");
    return 0;
}

int test_cubic_interpolation() {
    const std::array<float, 5> ramp{0.0F, 1.0F, 2.0F, 3.0F, 4.0F};
    const std::array<float, 5> constant{0.75F, 0.75F, 0.75F, 0.75F, 0.75F};
    if (!near(CubicHermiteInterpolator::read(ramp, 1.5), 1.5F)
        || !near(CubicHermiteInterpolator::read(ramp, 2.25), 2.25F))
        return fail("cubic interpolation did not preserve a linear ramp");
    if (!near(CubicHermiteInterpolator::read(constant, 2.4), 0.75F))
        return fail("cubic interpolation changed a constant signal");
    return 0;
}

int test_boundaries_and_invalid_positions() {
    const std::array<float, 3> samples{2.0F, 4.0F, 6.0F};
    if (CubicHermiteInterpolator::read(samples, -2.0) != 2.0F
        || CubicHermiteInterpolator::read(samples, 2.0) != 6.0F
        || CubicHermiteInterpolator::read(samples, 8.0) != 6.0F)
        return fail("interpolation boundary extension was not clamped");
    if (CubicHermiteInterpolator::read(samples, std::numeric_limits<double>::quiet_NaN()) != 0.0F
        || CubicHermiteInterpolator::read(std::span<const float>{}, 0.0) != 0.0F)
        return fail("invalid or empty interpolation input was not silent");
    return 0;
}

int test_periodic_wrap_rounding_boundaries() {
    const std::array<float, 8> samples{0, 1, 2, 3, 4, 5, 6, 7};
    const std::array<double, 8> positions{
        -1.0e-12, -1.0e-16, -5.55e-17, -1.0e-17,
        0.0, 1.0e-17, 1.0e-16, 1.0e-12};
    for (const double position : positions) {
        const float value = CubicHermiteInterpolator::read_periodic(
            samples, position, 0U, samples.size());
        if (!std::isfinite(value))
            return fail("periodic interpolation produced a non-finite boundary value");
    }
    const float rounded_negative = CubicHermiteInterpolator::read_periodic(
        samples, -5.55e-17, 0U, samples.size());
    if (!near(rounded_negative, samples[0]))
        return fail("negative epsilon wrapped to the exclusive stop frame");
    return 0;
}

int test_periodic_wrap_nonzero_crop_boundaries() {
    const std::array<float, 164> samples = [] {
        std::array<float, 164> values{};
        for (std::size_t i = 0U; i < values.size(); ++i)
            values[i] = static_cast<float>(i);
        return values;
    }();
    constexpr std::size_t first = 100U;
    constexpr std::size_t stop = 164U;
    constexpr double length = static_cast<double>(stop - first);

    // Probe representable positions immediately below several wrapped crop
    // boundaries. The returned sample must always be finite and in-range.
    for (int cycle = -2; cycle <= 2; ++cycle) {
        const double boundary = static_cast<double>(first)
            + static_cast<double>(cycle) * length;
        double position = std::nextafter(boundary, -std::numeric_limits<double>::infinity());
        for (int step = 0; step < 8; ++step) {
            const float value = CubicHermiteInterpolator::read_periodic(
                samples, position, first, stop);
            if (!std::isfinite(value) || value < static_cast<float>(first - 1U)
                || value > static_cast<float>(stop))
                return fail("periodic interpolation escaped a non-zero crop at a wrap boundary");
            position = std::nextafter(position, -std::numeric_limits<double>::infinity());
        }
    }
    return 0;
}

int test_view_interpolation() {
    const std::array<float, 4> left{0.0F, 1.0F, 2.0F, 3.0F};
    const std::array<float, 4> right{3.0F, 2.0F, 1.0F, 0.0F};
    const auto sample = SampleBufferView::create(
        {std::span<const float>{left}, std::span<const float>{right}}, 2U, FrameCount{4U});
    if (!sample)
        return fail("stereo fixture creation failed");
    if (!near(CubicHermiteInterpolator::read(*sample, 0U, 1.5), 1.5F)
        || !near(CubicHermiteInterpolator::read(*sample, 1U, 1.5), 1.5F)
        || CubicHermiteInterpolator::read(*sample, 2U, 1.5) != 0.0F)
        return fail("sample-view interpolation channel access failed");
    return 0;
}
} // namespace

int main() {
    if (test_views() != 0 || test_invalid_views() != 0
        || test_cubic_interpolation() != 0
        || test_boundaries_and_invalid_positions() != 0
        || test_periodic_wrap_rounding_boundaries() != 0
        || test_periodic_wrap_nonzero_crop_boundaries() != 0
        || test_view_interpolation() != 0)
        return 1;
    std::cout << "DSP primitive tests passed\n";
    return 0;
}
