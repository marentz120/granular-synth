#pragma once

#include "granular/core/types.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <type_traits>

namespace granular::core
{

// Non-owning borrowed view. Backing storage must outlive the process call; never retain it.
template <typename Sample>
class BasicAudioBusView final
{
    static_assert(std::is_same_v<Sample, float> || std::is_same_v<Sample, const float>);

public:
    using sample_type = Sample;
    using Channel = std::span<Sample>;

    [[nodiscard]] static std::optional<BasicAudioBusView> create(
        std::array<Channel, 2> channels,
        std::uint8_t channel_count,
        FrameCount frames) noexcept
    {
        if (channel_count > 2U)
        {
            return std::nullopt;
        }

        if (channel_count == 0U)
        {
            if (!channels[0].empty() || !channels[1].empty())
            {
                return std::nullopt;
            }
        }
        else
        {
            if (channels[0].size() != frames.value)
            {
                return std::nullopt;
            }

            if (channel_count == 1U && !channels[1].empty())
            {
                return std::nullopt;
            }

            if (channel_count == 2U && channels[1].size() != frames.value)
            {
                return std::nullopt;
            }
        }

        return BasicAudioBusView{channels, channel_count, frames};
    }

    [[nodiscard]] constexpr bool is_active() const noexcept
    {
        return channel_count_ != 0U;
    }

    [[nodiscard]] constexpr std::uint8_t channel_count() const noexcept
    {
        return channel_count_;
    }

    [[nodiscard]] constexpr FrameCount frames() const noexcept
    {
        return frames_;
    }

    [[nodiscard]] Channel channel(std::size_t index) const noexcept
    {
        if (index >= channel_count_)
        {
            return {};
        }

        return channels_[index];
    }

private:
    constexpr BasicAudioBusView(
        std::array<Channel, 2> channels,
        std::uint8_t channel_count,
        FrameCount frames) noexcept
        : channels_{channels},
          channel_count_{channel_count},
          frames_{frames}
    {
    }

    std::array<Channel, 2> channels_{};
    std::uint8_t channel_count_{0};
    FrameCount frames_{};
};

using AudioBusView = BasicAudioBusView<float>;
using ConstAudioBusView = BasicAudioBusView<const float>;

} // namespace granular::core
