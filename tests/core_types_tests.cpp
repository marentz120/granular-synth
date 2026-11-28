#include "granular/core/types.hpp"

#include <cmath>
#include <cstddef>
#include <iostream>
#include <limits>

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
    using granular::core::FrameCount;
    using granular::core::Generation;
    using granular::core::kLayerCount;
    using granular::core::LayerIndex;
    using granular::core::SampleOffset;
    using granular::core::SampleRate;

    static_assert(kLayerCount == 4U);

    for (std::size_t index = 0; index < kLayerCount; ++index)
    {
        const auto layer = LayerIndex::from(index);
        if (!layer.has_value() || layer->value() != index)
        {
            return fail("valid layer index was rejected or changed");
        }
    }

    if (LayerIndex::from(kLayerCount).has_value()
        || LayerIndex::from(std::numeric_limits<std::size_t>::max()).has_value())
    {
        return fail("out-of-range layer index was accepted");
    }

    constexpr FrameCount empty_block{0U};
    constexpr FrameCount block{64U};
    if (SampleOffset{0U}.is_valid_for(empty_block)
        || !SampleOffset{0U}.is_valid_for(block)
        || !SampleOffset{63U}.is_valid_for(block)
        || SampleOffset{64U}.is_valid_for(block))
    {
        return fail("sample-offset block-boundary validation failed");
    }

    constexpr Generation generation_a{42U};
    constexpr Generation generation_b{42U};
    constexpr Generation generation_c{43U};
    static_assert(generation_a == generation_b);
    static_assert(generation_a != generation_c);

    const auto valid_rate = SampleRate::from_hz(48000.0);
    if (!valid_rate.has_value() || valid_rate->hz() != 48000.0)
    {
        return fail("positive finite sample rate was rejected");
    }

    if (SampleRate::from_hz(0.0).has_value()
        || SampleRate::from_hz(-1.0).has_value()
        || SampleRate::from_hz(std::numeric_limits<double>::infinity()).has_value()
        || SampleRate::from_hz(std::numeric_limits<double>::quiet_NaN()).has_value())
    {
        return fail("invalid sample-rate representation was accepted");
    }

    std::cout << "Core domain value type tests passed\n";
    return 0;
}
