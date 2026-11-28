#include <array>
#include <concepts>
#include <cstddef>
#include <iostream>
#include <span>
#include <type_traits>

static_assert(__cplusplus >= 202002L, "GRANULAR SYNTH core requires C++20");
static_assert(std::same_as<std::span<float>::element_type, float>);
static_assert(std::same_as<std::span<const float>::element_type, const float>);
static_assert(std::is_trivially_copyable_v<std::span<const float>>);

int main()
{
    std::array<float, 4> samples{0.0F, 0.25F, 0.5F, 0.75F};
    std::span<float> mutable_view{samples};
    std::span<const float> read_only_view{samples};

    if (mutable_view.size() != 4U || read_only_view.size() != 4U)
    {
        std::cerr << "std::span extent smoke test failed\n";
        return 1;
    }

    mutable_view[0] = 1.0F;
    if (read_only_view.front() != 1.0F)
    {
        std::cerr << "std::span shared-view smoke test failed\n";
        return 2;
    }

    std::cout << "C++20 language and standard-library smoke test passed\n";
    return 0;
}
