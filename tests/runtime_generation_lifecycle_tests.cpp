#include "granular/core/runtime_generation_lifecycle.hpp"

#include <iostream>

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
    using granular::core::Generation;
    using granular::core::detail::RuntimeGenerationLifecycle;
    using granular::core::detail::RuntimeGenerationState;

    RuntimeGenerationLifecycle generation{Generation{17U}};
    if (generation.generation() != Generation{17U}
        || generation.state() != RuntimeGenerationState::building)
    {
        return fail("generation did not start in Building with its identity intact");
    }

    if (generation.transition_to(RuntimeGenerationState::active))
    {
        return fail("Building -> Active must be rejected");
    }

    constexpr RuntimeGenerationState active_path[] = {
        RuntimeGenerationState::ready,
        RuntimeGenerationState::published,
        RuntimeGenerationState::active,
        RuntimeGenerationState::retiring,
        RuntimeGenerationState::reclaimable,
        RuntimeGenerationState::reclaimed
    };

    for (const auto state : active_path)
    {
        if (!generation.transition_to(state) || generation.state() != state)
        {
            return fail("valid active-generation lifecycle transition was rejected");
        }
    }

    if (generation.transition_to(RuntimeGenerationState::building)
        || generation.transition_to(RuntimeGenerationState::active))
    {
        return fail("reclaimed generation must be terminal");
    }

    RuntimeGenerationLifecycle failed{Generation{18U}};
    if (!failed.transition_to(RuntimeGenerationState::failed)
        || !failed.transition_to(RuntimeGenerationState::reclaimable)
        || !failed.transition_to(RuntimeGenerationState::reclaimed))
    {
        return fail("failed candidate could not follow its reclamation path");
    }

    RuntimeGenerationLifecycle cancelled{Generation{19U}};
    if (!cancelled.transition_to(RuntimeGenerationState::ready)
        || !cancelled.transition_to(RuntimeGenerationState::cancelled)
        || !cancelled.transition_to(RuntimeGenerationState::reclaimable)
        || !cancelled.transition_to(RuntimeGenerationState::reclaimed))
    {
        return fail("cancelled candidate could not follow its reclamation path");
    }

    RuntimeGenerationLifecycle superseded{Generation{20U}};
    if (!superseded.transition_to(RuntimeGenerationState::ready)
        || !superseded.transition_to(RuntimeGenerationState::published)
        || !superseded.transition_to(RuntimeGenerationState::superseded)
        || !superseded.transition_to(RuntimeGenerationState::reclaimable)
        || !superseded.transition_to(RuntimeGenerationState::reclaimed))
    {
        return fail("superseded candidate could not follow its reclamation path");
    }

    RuntimeGenerationLifecycle active_cannot_be_cancelled{Generation{21U}};
    if (!active_cannot_be_cancelled.transition_to(RuntimeGenerationState::ready)
        || !active_cannot_be_cancelled.transition_to(RuntimeGenerationState::published)
        || !active_cannot_be_cancelled.transition_to(RuntimeGenerationState::active)
        || active_cannot_be_cancelled.transition_to(RuntimeGenerationState::cancelled))
    {
        return fail("active generation must not be cancelled directly");
    }

    std::cout << "Runtime generation lifecycle tests passed\n";
    return 0;
}
