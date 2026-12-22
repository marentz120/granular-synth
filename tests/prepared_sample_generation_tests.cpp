#include "granular/core/prepared_sample_generation.hpp"
#include "granular/core/runtime_activation_coordinator.hpp"
#include "granular/engine/granular_voice.hpp"

#include <array>
#include <cstddef>
#include <iostream>
#include <memory>
#include <optional>
#include <span>
#include <utility>

namespace
{
using granular::core::PreparedSampleAsset;
using granular::core::PreparedSampleGeneration;
using granular::core::RenderBoundaryResult;

struct BorrowingRuntimeState
{
    granular::core::SampleBufferView sample;

    [[nodiscard]] float read(std::size_t frame) const noexcept
    {
        return sample.channel(0U)[frame];
    }
};

struct SelfReferentialGranularState
{
    granular::core::SampleBufferView sample{};
    std::array<granular::core::GrainState, 4U> grains{};
    std::array<float, 8U> window{1.0F, 1.0F, 1.0F, 1.0F, 1.0F, 1.0F, 1.0F, 1.0F};
    std::optional<granular::core::GranularVoice> voice;

    bool prepare(const granular::core::SampleBufferView& view) noexcept
    {
        sample = view;
        auto prepared_voice = granular::core::GranularVoice::create(
            sample, grains, window, 0U, sample.frames().value, window.size(), 1U,
            0.0, 0.0, 1.0);
        if (!prepared_voice)
            return false;
        // The voice is placed in this already-stable generation object. Its spans
        // continue to refer to this->grains and this->window.
        voice.emplace(std::move(*prepared_voice));
        return true;
    }
};

using Generation = PreparedSampleGeneration<BorrowingRuntimeState>;
using GenerationHandle = std::unique_ptr<Generation>;
using Coordinator = granular::core::RuntimeActivationCoordinator<GenerationHandle, 2U, 1U>;

int fail(const char* message)
{
    std::cerr << message << '\n';
    return 1;
}

int test_generation_binds_asset_and_borrowed_runtime_state()
{
    auto asset = PreparedSampleAsset::create_mono({0.125F, 0.25F, -0.5F});
    auto generation = Generation::prepare(
        std::move(asset),
        [](const granular::core::SampleBufferView& view,
           std::optional<BorrowingRuntimeState>& slot) {
            slot.emplace(BorrowingRuntimeState{view});
            return true;
        });

    if (!generation || generation->runtime_state().read(2U) != -0.5F)
        return fail("prepared generation did not retain its borrowed PCM view");
    if (generation->asset().frames().value != 3U)
        return fail("generation asset extent mismatch");
    return 0;
}

int test_generation_handle_transfer_keeps_view_alive_until_housekeeping()
{
    Coordinator runtime;
    auto asset = PreparedSampleAsset::create_stereo({0.1F, 0.2F}, {-0.1F, -0.2F});
    auto first = Generation::prepare(
        std::move(asset),
        [](const granular::core::SampleBufferView& view,
           std::optional<BorrowingRuntimeState>& slot) {
            slot.emplace(BorrowingRuntimeState{view});
            return true;
        });
    if (!first || !runtime.try_publish(std::move(first)))
        return fail("generation publication failed");
    if (runtime.render_boundary() != RenderBoundaryResult::Activated)
        return fail("generation activation failed");

    auto replacement_asset = PreparedSampleAsset::create_mono({0.7F, 0.8F});
    auto replacement = Generation::prepare(
        std::move(replacement_asset),
        [](const granular::core::SampleBufferView& view,
           std::optional<BorrowingRuntimeState>& slot) {
            slot.emplace(BorrowingRuntimeState{view});
            return true;
        });
    if (!replacement || !runtime.try_publish(std::move(replacement)))
        return fail("replacement generation publication failed");
    if (runtime.render_boundary() != RenderBoundaryResult::Activated)
        return fail("replacement generation activation failed");

    auto retired = runtime.try_take_retired();
    if (!retired || !*retired)
        return fail("old generation was not transferred to Housekeeping");
    if ((*retired)->runtime_state().read(1U) != 0.2F
        || (*retired)->asset().channel_count() != 2U)
        return fail("retired runtime view invalid before reclamation");
    retired.reset();

    runtime.request_stop();
    if (runtime.render_boundary() != RenderBoundaryResult::StopAcknowledged)
        return fail("generation runtime stop was not acknowledged");
    auto active = runtime.take_active_after_stop();
    if (!active || !*active || (*active)->runtime_state().read(1U) != 0.8F)
        return fail("active generation view invalid before post-stop reclamation");
    active.reset();
    return 0;
}

int test_self_referential_granular_voice_is_constructed_in_generation_storage()
{
    using GranularGeneration = PreparedSampleGeneration<SelfReferentialGranularState>;
    auto asset = PreparedSampleAsset::create_mono(
        {0.0F, 0.1F, 0.2F, 0.3F, 0.4F, 0.5F, 0.6F, 0.7F,
         0.8F, 0.9F, 1.0F, 0.9F, 0.8F, 0.7F, 0.6F, 0.5F});
    auto generation = GranularGeneration::prepare(
        std::move(asset),
        [](const granular::core::SampleBufferView& view,
           std::optional<SelfReferentialGranularState>& slot) {
            slot.emplace();
            return slot->prepare(view);
        });

    if (!generation || !generation->runtime_state().voice)
        return fail("self-referential GranularVoice preparation failed");

    auto& state = generation->runtime_state();
    state.voice->reset();
    std::array<float, 1U> left{};
    std::array<float, 1U> right{};
    if (!state.voice->render_add(left, right))
        return fail("in-generation GranularVoice render failed");
    if (!state.grains[0U].active || state.voice->active_grain_count() != 1U)
        return fail("GranularVoice does not reference the generation-owned grain storage");
    return 0;
}

int test_failed_runtime_preparation_does_not_publish_partial_generation()
{
    auto asset = PreparedSampleAsset::create_mono({0.0F, 1.0F});
    auto generation = Generation::prepare(
        std::move(asset),
        [](const granular::core::SampleBufferView&,
           std::optional<BorrowingRuntimeState>&) {
            return false;
        });
    if (generation)
        return fail("failed runtime preparation published a partial generation");
    return 0;
}
} // namespace

int main()
{
    if (test_generation_binds_asset_and_borrowed_runtime_state() != 0)
        return 1;
    if (test_generation_handle_transfer_keeps_view_alive_until_housekeeping() != 0)
        return 1;
    if (test_self_referential_granular_voice_is_constructed_in_generation_storage() != 0)
        return 1;
    if (test_failed_runtime_preparation_does_not_publish_partial_generation() != 0)
        return 1;
    return 0;
}
