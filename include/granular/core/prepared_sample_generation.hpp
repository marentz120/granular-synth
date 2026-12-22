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

    template <typename Builder>
    [[nodiscard]] static std::unique_ptr<PreparedSampleGeneration> prepare(
        std::unique_ptr<PreparedSampleAsset> asset,
        Builder&& build_runtime_state)
    {
        if (!asset)
            return {};

        const auto sample_view = asset->view();
        if (!sample_view)
            return {};

        // Builder execution and generation allocation are preparation work.
        auto state = std::forward<Builder>(build_runtime_state)(*sample_view);
        if (!state)
            return {};

        return std::unique_ptr<PreparedSampleGeneration>(
            new PreparedSampleGeneration(std::move(asset), std::move(*state)));
    }

    [[nodiscard]] const PreparedSampleAsset& asset() const noexcept { return *asset_; }
    [[nodiscard]] const RuntimeState& runtime_state() const noexcept { return runtime_state_; }
    [[nodiscard]] RuntimeState& runtime_state() noexcept { return runtime_state_; }

private:
    PreparedSampleGeneration(
        std::unique_ptr<PreparedSampleAsset> asset,
        RuntimeState runtime_state) noexcept(std::is_nothrow_move_constructible_v<RuntimeState>)
        : asset_{std::move(asset)}, runtime_state_{std::move(runtime_state)}
    {
    }

    // Reverse member destruction destroys runtime_state_ before asset_.
    std::unique_ptr<PreparedSampleAsset> asset_;
    RuntimeState runtime_state_;
};

} // namespace granular::core
