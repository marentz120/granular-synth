#pragma once

#include "granular/core/audio_bus_view.hpp"
#include "granular/core/types.hpp"

#include <array>
#include <optional>
#include <span>

namespace granular::core
{

struct BlockContext;

// Non-owning process-call envelope. Bus memory, the input-bus list and context are borrowed.
// The view and all referenced storage must remain valid only for the active process call.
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
        const BlockContext* context) noexcept
    {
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
        const BlockContext* context) noexcept
        : main_output_{main_output},
          layer_outputs_{layer_outputs},
          input_buses_{input_buses},
          layer_inputs_{layer_inputs},
          frames_{frames},
          sample_rate_{sample_rate},
          context_{context}
    {
    }

    AudioBusView main_output_;
    std::array<AudioBusView, kLayerCount> layer_outputs_;
    std::span<const ConstAudioBusView> input_buses_;
    std::array<ConstAudioBusView, kLayerCount> layer_inputs_;
    FrameCount frames_;
    SampleRate sample_rate_;
    const BlockContext* context_;
};

} // namespace granular::core
