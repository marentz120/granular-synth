#include "granular/core/render_capacity.hpp"

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <type_traits>

namespace
{

int fail(const char* message)
{
    std::cerr << message << '\n';
    return 1;
}

using granular::core::FrameCount;
using granular::core::Generation;
using granular::core::RenderCapacity;

// Compile-time contract: real-time safe value semantics.
static_assert(std::is_trivially_copyable_v<RenderCapacity>);
static_assert(std::is_nothrow_copy_constructible_v<RenderCapacity>);
static_assert(noexcept(RenderCapacity::create(FrameCount{1U}, Generation{0U})));
static_assert(!std::is_default_constructible_v<RenderCapacity>,
              "capacity must only be obtainable through the validating factory");

// Compile-time evaluation of the factory and predicates.
static_assert(!RenderCapacity::create(FrameCount{0U}, Generation{1U}).has_value());
static_assert(RenderCapacity::create(FrameCount{1U}, Generation{1U}).has_value());
static_assert(RenderCapacity::create(FrameCount{64U}, Generation{3U})->admits(FrameCount{64U}));
static_assert(!RenderCapacity::create(FrameCount{64U}, Generation{3U})->admits(FrameCount{65U}));
static_assert(RenderCapacity::create(FrameCount{64U}, Generation{3U})->is_current_for(Generation{3U}));

} // namespace

int main()
{
    // Zero maximum capacity is rejected regardless of generation.
    if (RenderCapacity::create(FrameCount{0U}, Generation{0U}).has_value()
        || RenderCapacity::create(FrameCount{0U}, Generation{42U}).has_value())
    {
        return fail("zero maximum render capacity was accepted");
    }

    // Smallest valid capacity.
    const auto single = RenderCapacity::create(FrameCount{1U}, Generation{0U});
    if (!single.has_value() || single->max_frames() != FrameCount{1U}
        || single->generation() != Generation{0U})
    {
        return fail("single-frame capacity was rejected or changed");
    }
    if (!single->admits(FrameCount{0U}) || !single->admits(FrameCount{1U})
        || single->admits(FrameCount{2U}))
    {
        return fail("single-frame capacity boundary is wrong");
    }

    // Typical capacity: inclusive upper bound, zero frames always admitted.
    constexpr Generation active{7U};
    const auto capacity = RenderCapacity::create(FrameCount{512U}, active);
    if (!capacity.has_value())
    {
        return fail("valid capacity was rejected");
    }
    if (!capacity->admits(FrameCount{0U}) || !capacity->admits(FrameCount{511U})
        || !capacity->admits(FrameCount{512U}))
    {
        return fail("capacity rejected a frame count within bounds");
    }
    if (capacity->admits(FrameCount{513U})
        || capacity->admits(FrameCount{std::numeric_limits<std::size_t>::max()}))
    {
        return fail("capacity admitted a frame count above the declared maximum");
    }

    // Largest representable capacity is accepted; no product maximum is hardcoded.
    constexpr auto max_frames = std::numeric_limits<std::size_t>::max();
    const auto widest = RenderCapacity::create(FrameCount{max_frames}, Generation{1U});
    if (!widest.has_value() || !widest->admits(FrameCount{max_frames}))
    {
        return fail("maximum representable capacity was rejected");
    }

    // Generation matching is exact: older and newer generations are both not current.
    if (!capacity->is_current_for(Generation{7U}))
    {
        return fail("matching generation was not current");
    }
    if (capacity->is_current_for(Generation{6U}) || capacity->is_current_for(Generation{8U}))
    {
        return fail("non-matching generation was treated as current");
    }

    // No wrap-around or ordering semantics: the extreme values never alias each other.
    constexpr auto max_generation = std::numeric_limits<std::uint64_t>::max();
    const auto at_max = RenderCapacity::create(FrameCount{16U}, Generation{max_generation});
    if (!at_max.has_value() || !at_max->is_current_for(Generation{max_generation})
        || at_max->is_current_for(Generation{0U}))
    {
        return fail("generation extremes were compared incorrectly");
    }

    // Value equality covers both fields.
    const auto same = RenderCapacity::create(FrameCount{512U}, active);
    const auto other_frames = RenderCapacity::create(FrameCount{256U}, active);
    const auto other_generation = RenderCapacity::create(FrameCount{512U}, Generation{8U});
    if (!same.has_value() || !other_frames.has_value() || !other_generation.has_value()
        || *capacity != *same || *capacity == *other_frames || *capacity == *other_generation)
    {
        return fail("render capacity equality is wrong");
    }

    std::cout << "Render capacity tests passed\n";
    return 0;
}
