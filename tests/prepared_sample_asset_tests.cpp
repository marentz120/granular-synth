#include "granular/core/prepared_sample_asset.hpp"
#include "granular/core/runtime_activation_coordinator.hpp"
#include "gs/test/RtGuard.h"

#include <array>
#include <atomic>
#include <cstddef>
#include <iostream>
#include <limits>
#include <memory>
#include <utility>
#include <vector>

namespace
{
using granular::core::PreparedSampleAsset;
using granular::core::RenderBoundaryResult;

int fail(const char* message)
{
    std::cerr << message << '\n';
    return 1;
}

int test_mono_and_stereo_preparation()
{
    auto mono = PreparedSampleAsset::create_mono({0.0F, 0.25F, -0.5F, 1.0F});
    if (!mono || mono->channel_count() != 1U || mono->frames().value != 4U)
        return fail("mono asset preparation failed");
    const auto mono_view = mono->view();
    if (!mono_view || mono_view->channel(0U)[2U] != -0.5F
        || !mono_view->channel(1U).empty())
        return fail("mono asset view mismatch");

    auto stereo = PreparedSampleAsset::create_stereo(
        {0.0F, 0.25F, 0.5F}, {1.0F, -1.0F, 0.0F});
    if (!stereo || stereo->channel_count() != 2U || stereo->frames().value != 3U)
        return fail("stereo asset preparation failed");
    const auto stereo_view = stereo->view();
    if (!stereo_view || stereo_view->channel(0U)[1U] != 0.25F
        || stereo_view->channel(1U)[1U] != -1.0F)
        return fail("stereo asset view mismatch");
    return 0;
}

int test_invalid_assets_are_not_published()
{
    if (PreparedSampleAsset::create_mono({}))
        return fail("empty mono asset was accepted");
    if (PreparedSampleAsset::create_stereo({0.0F, 1.0F}, {0.0F}))
        return fail("mismatched stereo asset was accepted");
    if (PreparedSampleAsset::create_stereo({0.0F}, {}))
        return fail("empty stereo channel was accepted");

    const auto nan = std::numeric_limits<float>::quiet_NaN();
    const auto positive_inf = std::numeric_limits<float>::infinity();
    const auto negative_inf = -std::numeric_limits<float>::infinity();
    if (PreparedSampleAsset::create_mono({0.0F, nan}))
        return fail("NaN PCM was accepted");
    if (PreparedSampleAsset::create_mono({0.0F, positive_inf}))
        return fail("positive infinity PCM was accepted");
    if (PreparedSampleAsset::create_stereo({0.0F, 1.0F}, {0.0F, negative_inf}))
        return fail("negative infinity PCM was accepted");
    return 0;
}

struct DestructionCounter
{
    std::atomic<unsigned> count{0U};
};

struct CountedDeleter
{
    DestructionCounter* counter{nullptr};
    void operator()(PreparedSampleAsset* asset) const noexcept
    {
        delete asset;
        counter->count.fetch_add(1U, std::memory_order_relaxed);
    }
};

using AssetHandle = std::unique_ptr<PreparedSampleAsset, CountedDeleter>;
using AssetCoordinator =
    granular::core::RuntimeActivationCoordinator<AssetHandle, 2U, 1U>;

int test_generation_transfer_and_housekeeping_reclamation()
{
    DestructionCounter destroyed{};
    auto prepared = PreparedSampleAsset::create_mono({0.0F, 0.5F, -0.5F, 0.25F});
    if (!prepared)
        return fail("generation asset preparation failed");

    AssetHandle first{prepared.release(), CountedDeleter{&destroyed}};
    AssetCoordinator runtime;
    if (!runtime.try_publish(std::move(first)) || first)
        return fail("asset publication did not transfer ownership");
    if (runtime.render_boundary() != RenderBoundaryResult::Activated)
        return fail("asset generation activation failed");

    // The view is borrowed from the active generation and remains stable while
    // the coordinator owns the generation.
    auto second = PreparedSampleAsset::create_stereo({1.0F, 0.5F}, {-1.0F, -0.5F});
    if (!second)
        return fail("replacement asset preparation failed");
    AssetHandle replacement{second.release(), CountedDeleter{&destroyed}};
    if (!runtime.try_publish(std::move(replacement)) || replacement)
        return fail("replacement publication failed");

    if (runtime.render_boundary() != RenderBoundaryResult::Activated)
        return fail("replacement activation failed");
    if (destroyed.count.load(std::memory_order_relaxed) != 0U)
        return fail("asset was destroyed on Render activation");

    auto retired = runtime.try_take_retired();
    if (!retired || !*retired || (*retired)->channel_count() != 1U)
        return fail("old asset was not transferred to Housekeeping");
    if (destroyed.count.load(std::memory_order_relaxed) != 0U)
        return fail("retired asset was destroyed before Housekeeping reclamation");

    retired.reset();
    if (destroyed.count.load(std::memory_order_relaxed) != 1U)
        return fail("Housekeeping did not reclaim exactly one retired asset");

    runtime.request_stop();
    if (runtime.render_boundary() != RenderBoundaryResult::StopAcknowledged)
        return fail("runtime stop was not acknowledged");
    auto active = runtime.take_active_after_stop();
    active.reset();
    if (destroyed.count.load(std::memory_order_relaxed) != 2U)
        return fail("stopped active asset was not reclaimed exactly once");
    return 0;
}

int test_render_boundary_moves_do_not_allocate()
{
    using GuardedCoordinator =
        granular::core::RuntimeActivationCoordinator<std::unique_ptr<PreparedSampleAsset>, 2U, 1U>;
    GuardedCoordinator runtime;
    auto a = PreparedSampleAsset::create_mono({0.0F, 0.5F});
    auto b = PreparedSampleAsset::create_stereo({0.0F, 0.5F}, {1.0F, -1.0F});
    if (!a || !b || !runtime.try_publish(std::move(a)) || !runtime.try_publish(std::move(b)))
        return fail("guarded asset publication failed");

    gs::test::resetRealtimeViolations();
    {
        gs::test::RealtimeSectionGuard guard;
        if (runtime.render_boundary() != RenderBoundaryResult::Activated
            || runtime.render_boundary() != RenderBoundaryResult::Activated)
            return fail("guarded asset activation failed");
    }
    if (gs::test::realtimeViolationCount() != 0U)
        return fail("asset handle transfer triggered RT allocation/deallocation guard");

    runtime.request_stop();
    if (runtime.render_boundary() != RenderBoundaryResult::StopAcknowledged)
        return fail("guarded runtime stop failed");
    auto active = runtime.take_active_after_stop();
    active.reset();
    auto retired = runtime.try_take_retired();
    retired.reset();
    return 0;
}

int test_retirement_backpressure_preserves_asset_owner()
{
    DestructionCounter destroyed{};
    AssetCoordinator runtime;
    auto make_handle = [&destroyed](std::vector<float> pcm) {
        auto asset = PreparedSampleAsset::create_mono(std::move(pcm));
        return AssetHandle{asset.release(), CountedDeleter{&destroyed}};
    };

    auto a = make_handle({0.0F, 0.1F});
    if (!runtime.try_publish(std::move(a))
        || runtime.render_boundary() != RenderBoundaryResult::Activated)
        return fail("backpressure fixture failed to activate A");

    auto b = make_handle({0.2F, 0.3F});
    if (!runtime.try_publish(std::move(b))
        || runtime.render_boundary() != RenderBoundaryResult::Activated)
        return fail("backpressure fixture failed to activate B");

    auto c = make_handle({0.4F, 0.5F});
    if (!runtime.try_publish(std::move(c)))
        return fail("backpressure fixture failed to publish C");
    if (runtime.render_boundary() != RenderBoundaryResult::DeferredRetirementFull)
        return fail("full retirement queue did not defer C activation");
    if (!runtime.has_active_for_testing() || !runtime.has_pending_for_testing()
        || destroyed.count.load(std::memory_order_relaxed) != 0U)
        return fail("backpressure destroyed or lost an owned asset");

    auto retired_a = runtime.try_take_retired();
    if (!retired_a || !*retired_a || (*retired_a)->view()->channel(0U)[1U] != 0.1F)
        return fail("Housekeeping did not receive A");
    retired_a.reset();
    if (destroyed.count.load(std::memory_order_relaxed) != 1U)
        return fail("Housekeeping did not reclaim A");

    if (runtime.render_boundary() != RenderBoundaryResult::Activated)
        return fail("deferred C activation failed after retirement capacity returned");
    auto retired_b = runtime.try_take_retired();
    if (!retired_b || !*retired_b || (*retired_b)->view()->channel(0U)[1U] != 0.3F)
        return fail("Housekeeping did not receive B");
    retired_b.reset();

    runtime.request_stop();
    if (runtime.render_boundary() != RenderBoundaryResult::StopAcknowledged)
        return fail("backpressure fixture stop failed");
    auto active_c = runtime.take_active_after_stop();
    active_c.reset();
    if (destroyed.count.load(std::memory_order_relaxed) != 3U)
        return fail("all three assets were not reclaimed exactly once");
    return 0;
}
} // namespace


int test_borrowed_view_remains_valid_while_owner_is_transferred()
{
    DestructionCounter destroyed{};
    auto prepared = PreparedSampleAsset::create_stereo(
        {0.0F, 0.25F, 0.5F}, {1.0F, -0.5F, -1.0F});
    if (!prepared)
        return fail("stable-view fixture preparation failed");

    const auto borrowed = prepared->view();
    if (!borrowed)
        return fail("stable-view fixture did not expose a view");
    const auto* const left_address = borrowed->channel(0U).data();
    const auto* const right_address = borrowed->channel(1U).data();

    AssetHandle owner{prepared.release(), CountedDeleter{&destroyed}};
    AssetCoordinator runtime;
    if (!runtime.try_publish(std::move(owner))
        || runtime.render_boundary() != RenderBoundaryResult::Activated)
        return fail("stable-view owner transfer failed");

    // Moving the owning handle through the coordinator must not move the asset
    // object or its vectors. The borrowed spans remain valid while active.
    if (borrowed->channel(0U).data() != left_address
        || borrowed->channel(1U).data() != right_address
        || borrowed->channel(0U)[2U] != 0.5F
        || borrowed->channel(1U)[1U] != -0.5F
        || destroyed.count.load(std::memory_order_relaxed) != 0U)
        return fail("borrowed view changed or owner was reclaimed while active");

    runtime.request_stop();
    if (runtime.render_boundary() != RenderBoundaryResult::StopAcknowledged)
        return fail("stable-view runtime stop was not acknowledged");
    auto reclaimed = runtime.take_active_after_stop();
    if (!reclaimed || !*reclaimed)
        return fail("active asset owner was not returned after stop");
    if (borrowed->channel(0U)[1U] != 0.25F
        || borrowed->channel(1U)[2U] != -1.0F
        || destroyed.count.load(std::memory_order_relaxed) != 0U)
        return fail("borrowed view became invalid before owner reclamation");

    reclaimed.reset();
    if (destroyed.count.load(std::memory_order_relaxed) != 1U)
        return fail("transferred asset was not reclaimed exactly once");
    return 0;
}

int main()
{
    if (test_mono_and_stereo_preparation() != 0
        || test_invalid_assets_are_not_published() != 0
        || test_generation_transfer_and_housekeeping_reclamation() != 0
        || test_render_boundary_moves_do_not_allocate() != 0
        || test_retirement_backpressure_preserves_asset_owner() != 0
        || test_borrowed_view_remains_valid_while_owner_is_transferred() != 0)
        return 1;

    std::cout << "Prepared sample asset tests passed\n";
    return 0;
}
