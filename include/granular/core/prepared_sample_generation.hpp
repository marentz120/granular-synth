#pragma once

#include "granular/core/prepared_sample_asset.hpp"

#include <memory>
#include <optional>
#include <type_traits>
#include <utility>

namespace granular::core
{

// Preparation-time aggregate coupling an owning PCM asset to runtime state
// containing borrowed views into that asset. Publish one owning generation handle.
template <typename RuntimeState>
class PreparedSampleGeneration final
{
    static_assert(std::is_nothrow_destructible_v<RuntimeState>,
                  "generation runtime state must be nothrow destructible");

public:
    PreparedSampleGeneration(const PreparedSampleGeneration&) = delete;
    PreparedSampleGeneration& operator=(const PreparedSampleGeneration&) = delete;
    PreparedSampleGeneration(PreparedSampleGeneration&&) = delete;
    PreparedSampleGeneration& operator=(PreparedSampleGeneration&&) = delete;

    // The builder receives an empty in-generation slot and must emplace RuntimeState
    // there before binding any self-referential spans/pointers. RuntimeState is never
    // moved after those references are established.
    template <typename Builder>
    [[nodiscard]] static std::unique_ptr<PreparedSampleGeneration> prepare(
        std::unique_ptr<PreparedSampleAsset> asset,
        Builder&& build_runtime_state)
    {
        if (!asset)
            return {};

        auto generation = std::unique_ptr<PreparedSampleGeneration>(
            new PreparedSampleGeneration(std::move(asset)));
        const auto sample_view = generation->asset_->view();
        if (!sample_view)
            return {};

        // Builder execution, state construction and allocation are preparation work.
        if (!std::forward<Builder>(build_runtime_state)(
                *sample_view, generation->runtime_state_))
            return {};
        if (!generation->runtime_state_)
            return {};

        return generation;
    }

    [[nodiscard]] const PreparedSampleAsset& asset() const noexcept { return *asset_; }

    // Access is valid only while this generation is active on Render, or during
    // teardown after the coordinator has acknowledged Render stop.
    [[nodiscard]] const RuntimeState& runtime_state() const noexcept { return *runtime_state_; }
    [[nodiscard]] RuntimeState& runtime_state() noexcept { return *runtime_state_; }

private:
    explicit PreparedSampleGeneration(std::unique_ptr<PreparedSampleAsset> asset) noexcept
        : asset_{std::move(asset)}
    {
    }

    // Reverse member destruction destroys all runtime borrowers before releasing PCM.
    std::unique_ptr<PreparedSampleAsset> asset_;
    std::optional<RuntimeState> runtime_state_;
};

} // namespace granular::core
