#include "granular/core/runtime_lifecycle.hpp"

#include <iostream>
#include <type_traits>

namespace
{

using granular::core::Generation;
using granular::core::RuntimeLifecycle;
using granular::core::RuntimeLifecycleState;
using granular::core::RuntimeLifecycleTransition;

constexpr auto applied = RuntimeLifecycleTransition::Applied;
constexpr auto rejected = RuntimeLifecycleTransition::Rejected;

int fail(const char* message)
{
    std::cerr << message << '\\n';
    return 1;
}

static_assert(std::is_trivially_copyable_v<RuntimeLifecycle>);
static_assert(std::is_nothrow_copy_constructible_v<RuntimeLifecycle>);

constexpr bool valid_lifecycle_path_is_constexpr()
{
    RuntimeLifecycle lifecycle{Generation{17U}};
    if (lifecycle.mark_ready() != applied
        || lifecycle.mark_published() != applied
        || lifecycle.mark_active() != applied
        || lifecycle.begin_retirement() != applied
        || lifecycle.mark_reclaimable() != applied
        || lifecycle.mark_reclaimed() != applied)
    {
        return false;
    }

    return lifecycle.generation() == Generation{17U}
        && lifecycle.state() == RuntimeLifecycleState::Reclaimed
        && lifecycle.is_reclaimed();
}

static_assert(valid_lifecycle_path_is_constexpr());

} // namespace

int main()
{
    // Normal active-generation retirement path.
    RuntimeLifecycle active{Generation{1U}};
    if (active.state() != RuntimeLifecycleState::Building
        || active.mark_ready() != applied
        || active.mark_published() != applied
        || active.mark_active() != applied
        || active.begin_retirement() != applied
        || active.mark_reclaimable() != applied
        || !active.can_be_reclaimed()
        || active.mark_reclaimed() != applied
        || !active.is_reclaimed())
    {
        return fail("normal generation lifecycle failed");
    }

    // Preparation failure is reclaimable, but cannot be published or activated.
    RuntimeLifecycle failed{Generation{2U}};
    if (failed.mark_failed() != applied || !failed.is_abandoned()
        || !failed.can_be_reclaimed()
        || failed.mark_active() != rejected
        || failed.mark_reclaimed() != applied)
    {
        return fail("failed candidate lifecycle failed");
    }

    // A ready candidate may be cancelled before publication.
    RuntimeLifecycle cancelled{Generation{3U}};
    if (cancelled.mark_ready() != applied || cancelled.mark_cancelled() != applied
        || !cancelled.is_abandoned() || cancelled.mark_published() != rejected
        || cancelled.mark_reclaimed() != applied)
    {
        return fail("cancelled candidate lifecycle failed");
    }

    // A published candidate may be superseded, but never activated afterward.
    RuntimeLifecycle superseded{Generation{4U}};
    if (superseded.mark_ready() != applied || superseded.mark_published() != applied
        || superseded.mark_superseded() != applied || !superseded.is_abandoned()
        || superseded.mark_active() != rejected || superseded.mark_reclaimed() != applied)
    {
        return fail("superseded candidate lifecycle failed");
    }

    // Every invalid or out-of-order transition is rejected without state change.
    RuntimeLifecycle invalid{Generation{5U}};
    if (invalid.mark_active() != rejected
        || invalid.state() != RuntimeLifecycleState::Building
        || invalid.mark_reclaimable() != rejected
        || invalid.mark_reclaimed() != rejected
        || invalid.state() != RuntimeLifecycleState::Building)
    {
        return fail("invalid transition changed lifecycle state");
    }

    // Reclaimed generations are immutable terminal states.
    if (active.mark_reclaimed() != rejected
        || active.mark_ready() != rejected
        || active.state() != RuntimeLifecycleState::Reclaimed)
    {
        return fail("reclaimed generation accepted a later transition");
    }

    // Generation identity is preserved and is not interpreted as an ordering.
    if (failed.generation() != Generation{2U}
        || cancelled.generation() != Generation{3U}
        || superseded.generation() != Generation{4U})
    {
        return fail("generation identity changed during lifecycle transitions");
    }

    std::cout << "Runtime lifecycle state-machine tests passed\\n";
    return 0;
}
