#pragma once

#include "granular/core/sample_buffer_validation.hpp"

#include <array>
#include <cstdint>
#include <memory>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace granular::core
{

// Preparation-owned immutable PCM storage. Keep the asset at a stable address
// (normally behind unique_ptr) after publishing its borrowed view.
class PreparedSampleAsset final
{
public:
    PreparedSampleAsset(const PreparedSampleAsset&) = delete;
    PreparedSampleAsset& operator=(const PreparedSampleAsset&) = delete;
    PreparedSampleAsset(PreparedSampleAsset&&) = delete;
    PreparedSampleAsset& operator=(PreparedSampleAsset&&) = delete;

    [[nodiscard]] static std::unique_ptr<PreparedSampleAsset> create_mono(
        std::vector<float> pcm)
    {
        if (pcm.empty())
            return {};

        auto asset = std::unique_ptr<PreparedSampleAsset>(
            new PreparedSampleAsset(std::move(pcm), {}, 1U));
        if (!asset->has_valid_pcm())
            return {};
        return asset;
    }

    [[nodiscard]] static std::unique_ptr<PreparedSampleAsset> create_stereo(
        std::vector<float> left,
        std::vector<float> right)
    {
        if (left.empty() || left.size() != right.size())
            return {};

        auto asset = std::unique_ptr<PreparedSampleAsset>(
            new PreparedSampleAsset(std::move(left), std::move(right), 2U));
        if (!asset->has_valid_pcm())
            return {};
        return asset;
    }

    [[nodiscard]] std::uint8_t channel_count() const noexcept
    {
        return channel_count_;
    }

    [[nodiscard]] FrameCount frames() const noexcept
    {
        return FrameCount{channels_[0].size()};
    }

    // Borrowed view. Calling this is constant-time; the owner defines lifetime.
    [[nodiscard]] std::optional<SampleBufferView> view() const noexcept
    {
        return SampleBufferView::create(
            {std::span<const float>{channels_[0]}, std::span<const float>{channels_[1]}},
            channel_count_,
            FrameCount{channels_[0].size()});
    }

private:
    PreparedSampleAsset(
        std::vector<float> first,
        std::vector<float> second,
        std::uint8_t channel_count)
        : channels_{std::move(first), std::move(second)},
          channel_count_{channel_count}
    {
    }

    [[nodiscard]] bool has_valid_pcm() const noexcept
    {
        const auto sample_view = view();
        return sample_view && validate_sample_pcm(*sample_view).is_valid();
    }

    std::array<std::vector<float>, 2> channels_{};
    std::uint8_t channel_count_{0U};
};

} // namespace granular::core
