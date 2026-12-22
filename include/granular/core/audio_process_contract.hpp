#pragma once

#include "granular/core/process_block_view.hpp"

#include <algorithm>
#include <cstddef>
#include <type_traits>

namespace granular::core
{

enum class AudioProcessResult
{
    Processed,
    ProcessorFailedSilenced
};

namespace detail
{

inline void clear_audio_bus(AudioBusView bus) noexcept
{
    for (std::size_t channel_index = 0U; channel_index < bus.channel_count(); ++channel_index)
    {
        auto samples = bus.channel(channel_index);
        std::fill(samples.begin(), samples.end(), 0.0F);
    }
}

inline void clear_process_outputs(ProcessBlockView& block) noexcept
{
    clear_audio_bus(block.main_output());
    for (const auto& layer_output : block.layer_outputs())
    {
        clear_audio_bus(layer_output);
    }
}

} // namespace detail

// Invoke one fully prepared block on the current processing thread.
//
// Processor contract:
// - bool operator()(ProcessBlockView&) noexcept
// - true means every sample of every active output channel was written.
// - false means the output is invalid; this wrapper replaces all active outputs with silence.
// - the processor must not retain the borrowed block or any channel span.
// - the processor must not allocate, block, lock, perform I/O, log, or throw.
//
// The caller supplies a validated ProcessBlockView. No device or framework API is used here.
template <typename Processor>
    requires std::is_nothrow_invocable_r_v<bool, Processor&, ProcessBlockView&>
[[nodiscard]] AudioProcessResult process_audio_block(
    Processor& processor,
    ProcessBlockView& block) noexcept
{
    // An empty host callback is valid, but DSP is not invoked for an empty block.
    if (block.frames().value == 0U)
    {
        return AudioProcessResult::Processed;
    }

    if (processor(block))
    {
        return AudioProcessResult::Processed;
    }

    detail::clear_process_outputs(block);
    return AudioProcessResult::ProcessorFailedSilenced;
}

} // namespace granular::core
