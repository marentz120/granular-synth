cmake_minimum_required(VERSION 3.25)

project(GranularSynth
    VERSION 0.1.0
    DESCRIPTION "Framework-independent core foundation for GRANULAR SYNTH"
    LANGUAGES CXX
)

set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(GS_BUILD_TESTS "Build the headless test targets" ON)
option(GS_WERROR "Treat compiler warnings as errors" OFF)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(GsWarnings)
include(GsDeterminism)

add_library(gs_core INTERFACE)
add_library(GranularSynth::Core ALIAS gs_core)

target_compile_features(gs_core INTERFACE cxx_std_20)
target_include_directories(gs_core
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)
target_link_libraries(gs_core INTERFACE gs_warnings gs_determinism)

include(CTest)

if(BUILD_TESTING AND GS_BUILD_TESTS)
    add_executable(gs_build_smoke_tests tests/build_smoke_tests.cpp)
    target_link_libraries(gs_build_smoke_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.build_smoke COMMAND gs_build_smoke_tests)

    add_executable(gs_core_types_tests tests/core_types_tests.cpp)
    target_link_libraries(gs_core_types_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.core_types COMMAND gs_core_types_tests)

    add_executable(gs_audio_bus_view_tests tests/audio_bus_view_tests.cpp)
    target_link_libraries(gs_audio_bus_view_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.audio_bus_views COMMAND gs_audio_bus_view_tests)

    add_executable(gs_render_capacity_tests tests/render_capacity_tests.cpp)
    target_link_libraries(gs_render_capacity_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.render_capacity COMMAND gs_render_capacity_tests)

    add_executable(gs_process_block_view_tests tests/process_block_view_tests.cpp)
    target_link_libraries(gs_process_block_view_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.process_block_views COMMAND gs_process_block_view_tests)

    add_executable(gs_runtime_lifecycle_tests tests/runtime_lifecycle_tests.cpp)
    target_link_libraries(gs_runtime_lifecycle_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.runtime_lifecycle COMMAND gs_runtime_lifecycle_tests)

    add_executable(gs_spsc_transfer_queue_tests tests/spsc_transfer_queue_tests.cpp)
    target_include_directories(gs_spsc_transfer_queue_tests PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/support/include"
    )
    target_sources(gs_spsc_transfer_queue_tests PRIVATE
        tests/support/src/RtGuard.cpp
    )
    target_link_libraries(gs_spsc_transfer_queue_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.spsc_transfer_queue COMMAND gs_spsc_transfer_queue_tests)

    add_executable(gs_runtime_activation_coordinator_tests
        tests/runtime_activation_coordinator_tests.cpp
        tests/support/src/RtGuard.cpp
    )
    target_include_directories(gs_runtime_activation_coordinator_tests PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/support/include"
    )
    target_link_libraries(gs_runtime_activation_coordinator_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.runtime_activation_coordinator COMMAND gs_runtime_activation_coordinator_tests)

    add_executable(gs_audio_process_contract_tests
        tests/audio_process_contract_tests.cpp
        tests/support/src/RtGuard.cpp
    )
    target_include_directories(gs_audio_process_contract_tests PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/support/include"
    )
    target_link_libraries(gs_audio_process_contract_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.audio_process_contract COMMAND gs_audio_process_contract_tests)

    add_executable(gs_dsp_primitives_tests tests/dsp_primitives_tests.cpp)
    target_link_libraries(gs_dsp_primitives_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.dsp_primitives COMMAND gs_dsp_primitives_tests)

    add_executable(gs_sample_buffer_validation_tests tests/sample_buffer_validation_tests.cpp)
    target_link_libraries(gs_sample_buffer_validation_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.sample_buffer_validation COMMAND gs_sample_buffer_validation_tests)

    add_executable(gs_prepared_sample_asset_tests
        tests/prepared_sample_asset_tests.cpp
        tests/support/src/RtGuard.cpp
    )
    target_include_directories(gs_prepared_sample_asset_tests PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/support/include"
    )
    target_link_libraries(gs_prepared_sample_asset_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.prepared_sample_asset COMMAND gs_prepared_sample_asset_tests)

    add_executable(gs_prepared_sample_generation_tests tests/prepared_sample_generation_tests.cpp)
    target_link_libraries(gs_prepared_sample_generation_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.prepared_sample_generation COMMAND gs_prepared_sample_generation_tests)

    add_executable(gs_prepared_sampler_generation_tests tests/prepared_sampler_generation_tests.cpp)
    target_link_libraries(gs_prepared_sampler_generation_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.prepared_sampler_generation COMMAND gs_prepared_sampler_generation_tests)

    add_executable(gs_prepared_sampler_layer_generation_tests tests/prepared_sampler_layer_generation_tests.cpp)
    target_link_libraries(gs_prepared_sampler_layer_generation_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.prepared_sampler_layer_generation COMMAND gs_prepared_sampler_layer_generation_tests)

    add_executable(gs_prepared_granular_layer_generation_tests
        tests/prepared_granular_layer_generation_tests.cpp
        tests/support/src/RtGuard.cpp
    )
    target_include_directories(gs_prepared_granular_layer_generation_tests PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/support/include"
    )
    target_link_libraries(gs_prepared_granular_layer_generation_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.prepared_granular_layer_generation COMMAND gs_prepared_granular_layer_generation_tests)

    add_executable(gs_sampler_playback_cursor_tests tests/sampler_playback_cursor_tests.cpp)
    target_link_libraries(gs_sampler_playback_cursor_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.sampler_playback_cursor COMMAND gs_sampler_playback_cursor_tests)

    add_executable(gs_granular_voice_tests
        tests/granular_voice_tests.cpp
        tests/support/src/RtGuard.cpp
    )
    target_include_directories(gs_granular_voice_tests PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/support/include"
    )
    target_link_libraries(gs_granular_voice_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.granular_voice COMMAND gs_granular_voice_tests)

    add_executable(gs_four_layer_audio_engine_tests
        tests/four_layer_audio_engine_tests.cpp
        tests/support/src/RtGuard.cpp
    )
    target_include_directories(gs_four_layer_audio_engine_tests PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/support/include"
    )
    target_link_libraries(gs_four_layer_audio_engine_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.four_layer_audio_engine COMMAND gs_four_layer_audio_engine_tests)

    add_executable(gs_prepared_four_layer_generation_tests
        tests/prepared_four_layer_generation_tests.cpp
        tests/support/src/RtGuard.cpp
    )
    target_include_directories(gs_prepared_four_layer_generation_tests PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/support/include"
    )
    target_link_libraries(gs_prepared_four_layer_generation_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.prepared_four_layer_generation COMMAND gs_prepared_four_layer_generation_tests)

    add_executable(gs_sampler_layer_tests tests/sampler_layer_tests.cpp)
    target_link_libraries(gs_sampler_layer_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.sampler_layer COMMAND gs_sampler_layer_tests)

    add_executable(gs_granular_layer_tests
        tests/granular_layer_tests.cpp
        tests/support/src/RtGuard.cpp
    )
    target_include_directories(gs_granular_layer_tests PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/support/include"
    )
    target_link_libraries(gs_granular_layer_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.granular_layer COMMAND gs_granular_layer_tests)

    add_executable(gs_offline_render_tests
        tests/offline_render_tests.cpp
        tests/support/src/RtGuard.cpp
    )
    target_include_directories(gs_offline_render_tests PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/support/include"
    )
    target_link_libraries(gs_offline_render_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.offline_render COMMAND gs_offline_render_tests)

    # Test-only global new/delete instrumentation. It is not production code or a
    # real-time-safety proof; see tests/support/include/gs/test/RtGuard.h.
    add_executable(gs_rt_guard_tests
        tests/rt_guard_tests.cpp
        tests/support/src/RtGuard.cpp
    )
    target_include_directories(gs_rt_guard_tests PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/support/include"
    )
    target_compile_features(gs_rt_guard_tests PRIVATE cxx_std_20)
    target_link_libraries(gs_rt_guard_tests PRIVATE gs_warnings gs_determinism)
    add_test(NAME gs.rt_guard COMMAND gs_rt_guard_tests)

    add_test(NAME gs.no_framework_in_core
        COMMAND ${CMAKE_COMMAND}
            -D "GS_GUARD_DIR=${CMAKE_CURRENT_SOURCE_DIR}/include"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/GsNoFrameworkGuard.cmake"
    )

    add_test(NAME gs.realtime_core_guard
        COMMAND ${CMAKE_COMMAND}
            -D "GS_GUARD_DIR=${CMAKE_CURRENT_SOURCE_DIR}/include"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/GsRealtimeCoreGuard.cmake"
    )
endif()
