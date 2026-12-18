#include "granular/core/audio_bus_view.hpp"

#include <array>
#include <cstddef>
#include <iostream>
#include <span>
#include <type_traits>

namespace
{

int fail(const char* message)
{
    std::cerr << message << '\n';
    return 1;
}

} // namespace

int main()
{
    using granular::core::AudioBusView;
    using granular::core::ConstAudioBusView;
    using granular::core::FrameCount;

    constexpr FrameCount frames{64U};
    std::array<float, 64> left{};
    std::array<float, 64> right{};

    const std::array<std::span<float>, 2> stereo_channels{
        std::span<float>{left},
        std::span<float>{right}
    };
    const auto stereo = AudioBusView::create(stereo_channels, 2U, frames);
    if (!stereo.has_value() || !stereo->is_active()
        || stereo->channel_count() != 2U || stereo->frames() != frames
        || stereo->channel(0U).size() != frames.value
        || stereo->channel(1U).size() != frames.value
        || !stereo->channel(2U).empty())
    {
        return fail("valid stereo bus view was rejected or exposed invalid channels");
    }

    const std::array<std::span<float>, 2> mono_channels{
        std::span<float>{left},
        std::span<float>{}
    };
    const auto mono = AudioBusView::create(mono_channels, 1U, frames);
    if (!mono.has_value() || mono->channel_count() != 1U
        || mono->channel(0U).size() != frames.value
        || !mono->channel(1U).empty())
    {
        return fail("valid mono bus view was rejected or exposed a second channel");
    }

    const std::array<std::span<float>, 2> empty_channels{};
    const auto zero_frame_stereo = AudioBusView::create(empty_channels, 2U, FrameCount{0U});
    if (!zero_frame_stereo.has_value() || !zero_frame_stereo->is_active()
        || zero_frame_stereo->channel_count() != 2U
        || !zero_frame_stereo->channel(0U).empty()
        || !zero_frame_stereo->channel(1U).empty())
    {
        return fail("zero-frame stereo callback view was rejected");
    }

    const std::array<std::span<float>, 2> no_channels{};
    const auto inactive = AudioBusView::create(no_channels, 0U, frames);
    if (!inactive.has_value() || inactive->is_active()
        || inactive->channel_count() != 0U || inactive->frames() != frames
        || !inactive->channel(0U).empty())
    {
        return fail("valid inactive bus view was rejected");
    }

    const std::array<std::span<float>, 2> short_channels{
        std::span<float>{left.data(), 32U},
        std::span<float>{right}
    };
    if (AudioBusView::create(short_channels, 2U, frames).has_value()
        || AudioBusView::create(stereo_channels, 3U, frames).has_value()
        || AudioBusView::create(stereo_channels, 1U, frames).has_value()
        || AudioBusView::create(mono_channels, 0U, frames).has_value())
    {
        return fail("invalid bus channel count or extent was accepted");
    }

    const std::array<std::span<const float>, 2> const_channels{
        std::span<const float>{left},
        std::span<const float>{right}
    };
    const auto read_only = ConstAudioBusView::create(const_channels, 2U, frames);
    static_assert(std::is_same_v<ConstAudioBusView::sample_type, const float>);
    if (!read_only.has_value() || read_only->channel(0U).size() != frames.value)
    {
        return fail("valid read-only bus view was rejected");
    }

    std::cout << "Audio bus view tests passed\n";
    return 0;
}
