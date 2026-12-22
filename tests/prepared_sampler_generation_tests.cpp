#include "granular/core/prepared_sample_generation.hpp"
#include "granular/core/runtime_activation_coordinator.hpp"
#include "granular/engine/sampler_playback_cursor.hpp"

#include <cmath>
#include <iostream>
#include <memory>
#include <optional>
#include <utility>

namespace {
using granular::core::PreparedSampleAsset;
using granular::core::PreparedSampleGeneration;
using granular::core::RenderBoundaryResult;
using granular::core::SamplerPlaybackCursor;

struct SamplerRuntimeState final {
    explicit SamplerRuntimeState(granular::core::SampleBufferView view) noexcept : sample{view} {}

    granular::core::SampleBufferView sample;
    std::optional<SamplerPlaybackCursor> cursor;

    bool prepare() noexcept {
        auto prepared = SamplerPlaybackCursor::create(
            sample, 0U, sample.frames().value, 0.0, 1.0);
        if (!prepared)
            return false;
        cursor.emplace(std::move(*prepared));
        return true;
    }

    bool next(float& left, float& right) noexcept {
        return cursor && cursor->next_frame(left, right);
    }
};

using Generation = PreparedSampleGeneration<SamplerRuntimeState>;
using Handle = std::unique_ptr<Generation>;
using Coordinator = granular::core::RuntimeActivationCoordinator<Handle, 2U, 1U>;

int fail(const char* message) {
    std::cerr << message << '\\n';
    return 1;
}

bool near(float actual, float expected) noexcept {
    return std::abs(actual - expected) <= 1.0e-5F;
}

int test_sampler_cursor_borrows_generation_owned_pcm() {
    auto asset = PreparedSampleAsset::create_stereo(
        {0.0F, 0.25F, 0.5F, 0.75F}, {0.0F, -0.25F, -0.5F, -0.75F});
    auto generation = Generation::prepare(
        std::move(asset),
        [](const granular::core::SampleBufferView& view,
           std::optional<SamplerRuntimeState>& slot) {
            auto& state = slot.emplace(view);
            return state.prepare();
        });
    if (!generation || !generation->runtime_state().cursor)
        return fail("Sampler cursor was not prepared in generation state");

    for (const auto expected : {0.0F, 0.25F, 0.5F, 0.75F}) {
        float left = 0.0F;
        float right = 0.0F;
        if (!generation->runtime_state().next(left, right)
            || !near(left, expected) || !near(right, -expected))
            return fail("Sampler cursor did not read generation-owned stereo PCM");
    }
    if (generation->runtime_state().cursor->is_active())
        return fail("Sampler cursor did not stop at the asset extent");
    return 0;
}

int test_sampler_generation_is_reclaimed_only_after_retirement_transfer() {
    Coordinator coordinator;
    auto make_generation = [](float first) {
        auto asset = PreparedSampleAsset::create_mono({first, first + 0.25F, first + 0.5F});
        return Generation::prepare(
            std::move(asset),
            [](const granular::core::SampleBufferView& view,
               std::optional<SamplerRuntimeState>& slot) {
                auto& state = slot.emplace(view);
                return state.prepare();
            });
    };

    auto first = make_generation(0.0F);
    if (!first || !coordinator.try_publish(std::move(first))
        || coordinator.render_boundary() != RenderBoundaryResult::Activated)
        return fail("initial Sampler generation activation failed");

    auto replacement = make_generation(0.5F);
    if (!replacement || !coordinator.try_publish(std::move(replacement))
        || coordinator.render_boundary() != RenderBoundaryResult::Activated)
        return fail("replacement Sampler generation activation failed");

    auto retired = coordinator.try_take_retired();
    if (!retired || !*retired)
        return fail("retired Sampler generation was not transferred to Housekeeping");
    float left = 0.0F;
    float right = 0.0F;
    if (!(*retired)->runtime_state().next(left, right) || !near(left, 0.0F))
        return fail("retired Sampler cursor lost its borrowed PCM before reclamation");
    retired.reset();

    coordinator.request_stop();
    if (coordinator.render_boundary() != RenderBoundaryResult::StopAcknowledged)
        return fail("Sampler generation stop was not acknowledged");
    auto active = coordinator.take_active_after_stop();
    if (!active || !*active || !(*active)->runtime_state().next(left, right)
        || !near(left, 0.5F))
        return fail("active Sampler generation was invalid before post-stop reclamation");
    active.reset();
    return 0;
}
} // namespace

int main() {
    if (test_sampler_cursor_borrows_generation_owned_pcm() != 0)
        return 1;
    if (test_sampler_generation_is_reclaimed_only_after_retirement_transfer() != 0)
        return 1;
    return 0;
}
