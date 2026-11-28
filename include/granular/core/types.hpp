#pragma once

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <optional>

namespace granular::core
{

inline constexpr std::size_t kLayerCount = 4;

struct FrameCount final
{
    std::size_t value{0};

    friend constexpr bool operator==(FrameCount, FrameCount) noexcept = default;
};

struct SampleOffset final
{
    std::size_t value{0};

    [[nodiscard]] constexpr bool is_valid_for(FrameCount frame_count) const noexcept
    {
        return value < frame_count.value;
    }

    friend constexpr bool operator==(SampleOffset, SampleOffset) noexcept = default;
};

struct Generation final
{
    std::uint64_t value{0};

    friend constexpr bool operator==(Generation, Generation) noexcept = default;
};

class LayerIndex final
{
public:
    [[nodiscard]] static constexpr std::optional<LayerIndex> from(std::size_t value) noexcept
    {
        if (value >= kLayerCount)
        {
            return std::nullopt;
        }

        return LayerIndex{static_cast<std::uint8_t>(value)};
    }

    [[nodiscard]] constexpr std::uint8_t value() const noexcept
    {
        return value_;
    }

    friend constexpr bool operator==(LayerIndex, LayerIndex) noexcept = default;

private:
    explicit constexpr LayerIndex(std::uint8_t value) noexcept
        : value_{value}
    {
    }

    std::uint8_t value_;
};

class SampleRate final
{
public:
    // This validates the representation only. Supported device rates remain a Q-T17 gate.
    [[nodiscard]] static std::optional<SampleRate> from_hz(double hz) noexcept
    {
        if (!std::isfinite(hz) || hz <= 0.0)
        {
            return std::nullopt;
        }

        return SampleRate{hz};
    }

    [[nodiscard]] double hz() const noexcept
    {
        return hz_;
    }

private:
    explicit SampleRate(double hz) noexcept
        : hz_{hz}
    {
    }

    double hz_;
};

} // namespace granular::core
