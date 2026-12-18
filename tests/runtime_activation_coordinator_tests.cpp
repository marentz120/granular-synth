#include "granular/core/runtime_activation_coordinator.hpp"
#include "gs/test/RtGuard.h"

#include <cstdint>
#include <iostream>
#include <memory>
#include <utility>

namespace
{

using Coordinator = granular::core::RuntimeActivationCoordinator<std::unique_ptr<int>, 2U, 1U>;
using granular::core::RenderBoundaryResult;

int fail(const char* message)
{
    std::cerr << message << '\n';
    return 1;
}

int test_initial_activation_and_retirement_backpressure()
{
    Coordinator runtime;
    auto a = std::make_unique<int>(1);
    if (!runtime.try_publish(std::move(a)) || a)
        return fail("publication did not transfer A");

    if (runtime.render_boundary() != RenderBoundaryResult::Activated
        || !runtime.has_active_for_testing())
        return fail("initial activation failed");

    auto b = std::make_unique<int>(2);
    if (!runtime.try_publish(std::move(b)) || b)
        return fail("publication did not transfer B");
    if (runtime.render_boundary() != RenderBoundaryResult::Activated)
        return fail("B activation failed");
    auto retired_a = runtime.try_take_retired();
    if (!retired_a || !*retired_a || **retired_a != 1)
        return fail("A was not retired exactly once");

    auto c = std::make_unique<int>(3);
    if (!runtime.try_publish(std::move(c)) || c)
        return fail("publication did not transfer C");

    // Retirement capacity is one. B occupies the slot until Housekeeping drains A.
    if (runtime.render_boundary() != RenderBoundaryResult::Activated)
        return fail("C should activate after A was drained");
    auto retired_b = runtime.try_take_retired();
    if (!retired_b || !*retired_b || **retired_b != 2)
        return fail("B was not retired exactly once");

    auto d = std::make_unique<int>(4);
    auto e = std::make_unique<int>(5);
    if (!runtime.try_publish(std::move(d)) || !runtime.try_publish(std::move(e)))
        return fail("could not fill publication queue");

    // The first boundary retires C and activates D; the next leaves D active and E pending
    // only if retirement is full. Fill it with C, then verify backpressure on next boundary.
    if (runtime.render_boundary() != RenderBoundaryResult::Activated)
        return fail("D activation failed");
    if (runtime.render_boundary() != RenderBoundaryResult::DeferredRetirementFull)
        return fail("full retirement did not defer activation");
    if (!runtime.has_active_for_testing() || !runtime.has_pending_for_testing())
        return fail("backpressure did not preserve active and pending handles");

    auto retired_c = runtime.try_take_retired();
    if (!retired_c || !*retired_c || **retired_c != 3)
        return fail("C was not retained for Housekeeping");
    if (runtime.render_boundary() != RenderBoundaryResult::Activated)
        return fail("deferred E activation failed");
    auto retired_d = runtime.try_take_retired();
    if (!retired_d || !*retired_d || **retired_d != 4)
        return fail("D was not retired exactly once");

    return 0;
}

int test_publication_full_preserves_owner_and_shutdown_handoff()
{
    Coordinator runtime;
    auto first = std::make_unique<int>(10);
    auto second = std::make_unique<int>(11);
    auto rejected = std::make_unique<int>(12);

    if (!runtime.try_publish(std::move(first)) || !runtime.try_publish(std::move(second)))
        return fail("could not fill publication queue");
    if (runtime.try_publish(std::move(rejected)) || !rejected || *rejected != 12)
        return fail("full publication did not preserve producer ownership");

    if (runtime.render_boundary() != RenderBoundaryResult::Activated)
        return fail("first shutdown fixture activation failed");
    runtime.request_stop();
    if (runtime.render_boundary() != RenderBoundaryResult::StopAcknowledged
        || !runtime.stop_acknowledged())
        return fail("Render stop acknowledgement failed");

    auto active = runtime.take_active_after_stop();
    if (!active || !*active || **active != 10)
        return fail("active handle was not transferred after stop ack");
    if (runtime.take_pending_after_stop())
        return fail("unexpected pending handle");

    // A second published candidate remains queued until producer join and quiescent handoff.
    if (runtime.try_take_published_after_stop())
        return fail("publication drained before producer stop was declared");
    runtime.mark_publication_producer_stopped_after_join();
    auto queued = runtime.try_take_published_after_stop();
    if (!queued || !*queued || **queued != 11)
        return fail("publication queue was not drained after quiescent handoff");
    if (runtime.try_take_published_after_stop())
        return fail("publication queue should be empty");

    return 0;
}


int test_shutdown_preserves_active_and_pending()
{
    Coordinator runtime;
    auto a = std::make_unique<int>(20);
    if (!runtime.try_publish(std::move(a))
        || runtime.render_boundary() != RenderBoundaryResult::Activated)
        return fail("shutdown fixture failed to activate A");

    auto b = std::make_unique<int>(21);
    if (!runtime.try_publish(std::move(b))
        || runtime.render_boundary() != RenderBoundaryResult::Activated)
        return fail("shutdown fixture failed to activate B");

    auto c = std::make_unique<int>(22);
    if (!runtime.try_publish(std::move(c))
        || runtime.render_boundary() != RenderBoundaryResult::DeferredRetirementFull)
        return fail("shutdown fixture failed to retain pending C");

    runtime.request_stop();
    if (runtime.render_boundary() != RenderBoundaryResult::StopAcknowledged)
        return fail("shutdown fixture did not acknowledge stop");

    auto active = runtime.take_active_after_stop();
    auto pending = runtime.take_pending_after_stop();
    if (!active || !*active || **active != 21
        || !pending || !*pending || **pending != 22)
        return fail("shutdown did not transfer both active and pending handles");

    auto retired = runtime.try_take_retired();
    if (!retired || !*retired || **retired != 20)
        return fail("shutdown fixture lost its previously retired generation");
    return 0;
}

int test_selected_render_allocation_guard()
{
    using GuardedCoordinator =
        granular::core::RuntimeActivationCoordinator<std::uint64_t, 2U, 1U>;
    GuardedCoordinator runtime;
    std::uint64_t a = 1U;
    std::uint64_t b = 2U;

    gs::test::resetRealtimeViolations();
    {
        gs::test::RealtimeSectionGuard guard;
        if (!runtime.try_publish(std::move(a)) || !runtime.try_publish(std::move(b)))
            return fail("guarded publication failed");
        if (runtime.render_boundary() != RenderBoundaryResult::Activated)
            return fail("guarded initial activation failed");
        if (runtime.render_boundary() != RenderBoundaryResult::Activated)
            return fail("guarded second activation failed");
        auto retired = runtime.try_take_retired();
        if (!retired || *retired != 1U)
            return fail("guarded retirement failed");
    }
    if (gs::test::realtimeViolationCount() != 0U)
        return fail("coordinator triggered selected allocation/deallocation guard");
    return 0;
}

} // namespace

int main()
{
    if (test_initial_activation_and_retirement_backpressure() != 0)
        return 1;
    if (test_publication_full_preserves_owner_and_shutdown_handoff() != 0)
        return 1;
    if (test_shutdown_preserves_active_and_pending() != 0)
        return 1;
    if (test_selected_render_allocation_guard() != 0)
        return 1;

    std::cout << "Runtime activation coordinator tests passed\n";
    return 0;
}
