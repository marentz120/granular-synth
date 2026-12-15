#pragma once

#include "granular/core/audio_bus_view.hpp"
#include "granular/core/render_capacity.hpp"
#include "granular/core/types.hpp"

#include <array>
#include <optional>
#include <span>

namespace granular::core
{

struct BlockContext;

// Non-owning process-call envelope. Bus memory, the input-bus list and context are borrowed.
// The view and all referenced storage must remain valid only for the active process call.
//
// Creation rejects a block when:
// - the declared render capacity was not prepared for the active generation (exact match), or
// - the block frame count exceeds the declared render capacity, or
// - any bus frame extent differs from the block frame count.
// Rejection is reported as std::nullopt; no allocation, locking or I/O is performed.
class ProcessBlockView final
{
public:
    [[nodiscard]] static std::optional<ProcessBlockView> create(
        AudioBusView main_output,
        std::array<AudioBusView, kLayerCount> layer_outputs,
        std::span<const ConstAudioBusView> input_buses,
        std::array<ConstAudioBusView, kLayerCount> layer_inputs,
        FrameCount frames,
        SampleRate sample_rate,
        RenderCapacity capacity,
        Generation active_generation,
        const BlockContext* context) noexcept
    {
        if (!capacity.is_current_for(active_generation))
        {
            return std::nullopt;
        }

        if (!capacity.admits(frames))
        {
            return std::nullopt;
        }

        if (main_output.frames() != frames)
        {
            return std::nullopt;
        }

        for (const auto& bus : layer_outputs)
        {
            if (bus.frames() != frames)
            {
                return std::nullopt;
            }
        }

        for (const auto& bus : input_buses)
        {
            if (bus.frames() != frames)
            {
                return std::nullopt;
            }
        }

        for (const auto& bus : layer_inputs)
        {
            if (bus.frames() != frames)
            {
                return std::nullopt;
            }
        }

        return ProcessBlockView{
            main_output,
            layer_outputs,
            input_buses,
            layer_inputs,
            frames,
            sample_rate,
            capacity,
            context
        };
    }

    [[nodiscard]] const AudioBusView& main_output() const noexcept
    {
        return main_output_;
    }

    [[nodiscard]] const std::array<AudioBusView, kLayerCount>& layer_outputs() const noexcept
    {
        return layer_outputs_;
    }

    [[nodiscard]] std::span<const ConstAudioBusView> input_buses() const noexcept
    {
        return input_buses_;
    }

    [[nodiscard]] const std::array<ConstAudioBusView, kLayerCount>& layer_inputs() const noexcept
    {
        return layer_inputs_;
    }

    [[nodiscard]] constexpr FrameCount frames() const noexcept
    {
        return frames_;
    }

    [[nodiscard]] const SampleRate& sample_rate() const noexcept
    {
        return sample_rate_;
    }

    // Capacity the block was validated against. Its generation equals the active generation
    // supplied at creation.
    [[nodiscard]] constexpr RenderCapacity capacity() const noexcept
    {
        return capacity_;
    }

    [[nodiscard]] const BlockContext* context() const noexcept
    {
        return context_;
    }

private:
    ProcessBlockView(
        AudioBusView main_output,
        std::array<AudioBusView, kLayerCount> layer_outputs,
        std::span<const ConstAudioBusView> input_buses,
        std::array<ConstAudioBusView, kLayerCount> layer_inputs,
        FrameCount frames,
        SampleRate sample_rate,
        RenderCapacity capacity,
        const BlockContext* context) noexcept
        : main_output_{main_output},
          layer_outputs_{layer_outputs},
          input_buses_{input_buses},
          layer_inputs_{layer_inputs},
          frames_{frames},
          sample_rate_{sample_rate},
          capacity_{capacity},
          context_{context}
    {
    }

    AudioBusView main_output_;
    std::array<AudioBusView, kLayerCount> layer_outputs_;
    std::span<const ConstAudioBusView> input_buses_;
    std::array<ConstAudioBusView, kLayerCount> layer_inputs_;
    FrameCount frames_;
    SampleRate sample_rate_;
    RenderCapacity capacity_;
    const BlockContext* context_;
};

} // namespace granular::core
