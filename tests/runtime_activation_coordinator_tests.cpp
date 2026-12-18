#include "granular/core/runtime_activation_coordinator.hpp"
#include "gs/test/RtGuard.h"

#include <array>
#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <memory>
#include <thread>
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

    if (runtime.render_boundary() != RenderBoundaryResult::Activated)
        return fail("C should activate after A was drained");
    auto retired_b = runtime.try_take_retired();
    if (!retired_b || !*retired_b || **retired_b != 2)
        return fail("B was not retired exactly once");

    auto d = std::make_unique<int>(4);
    auto e = std::make_unique<int>(5);
    if (!runtime.try_publish(std::move(d)) || !runtime.try_publish(std::move(e)))
        return fail("could not fill publication queue");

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

struct DestructionLedger
{
    static constexpr std::size_t count = 50000U;
    std::array<std::atomic<unsigned>, count> destructions{};

    void record(std::size_t id) noexcept
    {
        destructions[id].fetch_add(1U, std::memory_order_relaxed);
    }

    [[nodiscard]] bool exactly_once() const noexcept
    {
        for (const auto& count_for_id : destructions)
        {
            if (count_for_id.load(std::memory_order_relaxed) != 1U)
                return false;
        }
        return true;
    }
};

struct TrackedPayload
{
    TrackedPayload(std::size_t value, DestructionLedger* target) noexcept
        : id(value), ledger(target)
    {
    }

    TrackedPayload(const TrackedPayload&) = delete;
    TrackedPayload& operator=(const TrackedPayload&) = delete;

    std::size_t id;
    DestructionLedger* ledger;

    ~TrackedPayload() noexcept
    {
        ledger->record(id);
    }
};

int test_concurrent_activation_retirement_and_shutdown_stress()
{
    constexpr std::size_t transfer_count = DestructionLedger::count;
    using StressCoordinator =
        granular::core::RuntimeActivationCoordinator<std::unique_ptr<TrackedPayload>, 64U, 64U>;

    StressCoordinator runtime;
    DestructionLedger ledger{};
    std::atomic<std::size_t> activated{0U};
    std::atomic<bool> housekeeping_stop{false};

    std::thread housekeeping([&runtime, &housekeeping_stop] {
        while (!housekeeping_stop.load(std::memory_order_acquire))
        {
            auto retired = runtime.try_take_retired();
            if (!retired)
                std::this_thread::yield();
        }

        while (runtime.try_take_retired())
        {
        }
    });

    std::thread render([&runtime, &activated] {
        for (;;)
        {
            const auto result = runtime.render_boundary();
            if (result == RenderBoundaryResult::Activated)
                activated.fetch_add(1U, std::memory_order_release);
            else if (result == RenderBoundaryResult::StopAcknowledged)
                break;
            else
                std::this_thread::yield();
        }
    });

    std::thread producer([&runtime, &ledger] {
        for (std::size_t id = 0U; id < transfer_count; ++id)
        {
            auto candidate = std::make_unique<TrackedPayload>(id, &ledger);
            while (!runtime.try_publish(std::move(candidate)))
                std::this_thread::yield();
        }
    });

    producer.join();

    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(10);
    while (activated.load(std::memory_order_acquire) < transfer_count
        && std::chrono::steady_clock::now() < deadline)
    {
        std::this_thread::yield();
    }
    const bool all_activated = activated.load(std::memory_order_acquire) == transfer_count;

    runtime.request_stop();
    render.join();

    auto active = runtime.take_active_after_stop();
    auto pending = runtime.take_pending_after_stop();
    active.reset();
    pending.reset();

    runtime.mark_publication_producer_stopped_after_join();
    while (runtime.try_take_published_after_stop())
    {
    }

    housekeeping_stop.store(true, std::memory_order_release);
    housekeeping.join();

    while (runtime.try_take_retired())
    {
    }

    if (!all_activated)
        return fail("concurrent stress timed out before every candidate activated");
    if (!ledger.exactly_once())
        return fail("concurrent stress lost or duplicated a generation handle");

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
    if (test_concurrent_activation_retirement_and_shutdown_stress() != 0)
        return 1;
    if (test_selected_render_allocation_guard() != 0)
        return 1;

    std::cout << "Runtime activation coordinator tests passed\n";
    return 0;
}
