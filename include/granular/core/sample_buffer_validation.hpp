#pragma once

#include "granular/core/sample_buffer_view.hpp"

#include <cmath>
#include <cstddef>
#include <cstdint>

namespace granular::core
{

enum class SamplePcmValidationStatus
{
    Valid,
    NonFiniteSample
};

struct SamplePcmValidationResult final
{
    SamplePcmValidationStatus status{SamplePcmValidationStatus::Valid};
    std::uint8_t channel_index{0U};
    std::size_t frame_index{0U};

    [[nodiscard]] constexpr bool is_valid() const noexcept
    {
        return status == SamplePcmValidationStatus::Valid;
    }
};

// Preparation-time validation only. Call from Loader/Housekeeping, never from Render.
// Reports the first invalid sample in deterministic channel-major, frame-major order.
[[nodiscard]] inline SamplePcmValidationResult validate_sample_pcm(
    const SampleBufferView& sample) noexcept
{
    for (std::uint8_t channel_index = 0U;
         channel_index < sample.channel_count();
         ++channel_index)
    {
        const auto samples = sample.channel(channel_index);
        for (std::size_t frame_index = 0U; frame_index < samples.size(); ++frame_index)
        {
            if (!std::isfinite(samples[frame_index]))
            {
                return {
                    SamplePcmValidationStatus::NonFiniteSample,
                    channel_index,
                    frame_index
                };
            }
        }
    }

    return {};
}

} // namespace granular::core
