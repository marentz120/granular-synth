#pragma once

#include "granular/core/sample_buffer_validation.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>
#include <utility>
#include <vector>

namespace granular::core
{

// Preparation-owned immutable PCM storage. Keep the asset itself at a stable
// address (normally behind unique_ptr) once its view has been published.
// Construction and destruction belong to non-Render contexts.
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
        if (!asset->view().has_value())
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
        if (!asset->view().has_value())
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

    // Borrowed view: valid only while this owning asset remains alive.
    [[nodiscard]] std::optional<SampleBufferView> view() const noexcept
    {
        std::array<SampleBufferView::Channel, 2> views{
            std::span<const float>{channels_[0]},
            std::span<const float>{channels_[1]}
        };
        const auto result = SampleBufferView::create(
            views, channel_count_, FrameCount{channels_[0].size()});
        if (!result || !validate_sample_pcm(*result).is_valid())
            return std::nullopt;
        return result;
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

    std::array<std::vector<float>, 2> channels_{};
    std::uint8_t channel_count_{0U};
};

} // namespace granular::core
