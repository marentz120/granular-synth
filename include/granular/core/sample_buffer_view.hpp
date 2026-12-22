#pragma once
#include "granular/core/types.hpp"
#include <array>
#include <cstdint>
#include <optional>
#include <span>

namespace granular::core {

// Immutable, non-owning view over decoded mono/stereo float PCM.
// Backing storage is owned and prepared elsewhere and must outlive every render using it.
class SampleBufferView final {
public:
    using Channel = std::span<const float>;

    [[nodiscard]] static std::optional<SampleBufferView> create(
        std::array<Channel, 2> channels,
        std::uint8_t channel_count,
        FrameCount frames) noexcept
    {
        if (channel_count == 0U || channel_count > 2U || frames.value == 0U)
            return std::nullopt;
        if (channels[0].size() != frames.value)
            return std::nullopt;
        if (channel_count == 1U) {
            if (!channels[1].empty())
                return std::nullopt;
        } else if (channels[1].size() != frames.value) {
            return std::nullopt;
        }
        return SampleBufferView{channels, channel_count, frames};
    }

    [[nodiscard]] constexpr std::uint8_t channel_count() const noexcept { return channel_count_; }
    [[nodiscard]] constexpr FrameCount frames() const noexcept { return frames_; }

    [[nodiscard]] Channel channel(std::size_t index) const noexcept {
        if (index >= channel_count_)
            return {};
        return channels_[index];
    }

private:
    constexpr SampleBufferView(
        std::array<Channel, 2> channels,
        std::uint8_t channel_count,
        FrameCount frames) noexcept
        : channels_{channels}, channel_count_{channel_count}, frames_{frames} {}

    std::array<Channel, 2> channels_{};
    std::uint8_t channel_count_{0U};
    FrameCount frames_{};
};

} // namespace granular::core
