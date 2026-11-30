cmake_minimum_required(VERSION 3.25)

project(GranularSynth
    VERSION 0.1.0
    DESCRIPTION "Framework-independent core foundation for GRANULAR SYNTH"
    LANGUAGES CXX
)

set(CMAKE_CXX_EXTENSIONS OFF)

option(GS_BUILD_TESTS "Build the headless test targets" ON)

add_library(gs_core INTERFACE)
add_library(GranularSynth::Core ALIAS gs_core)

target_compile_features(gs_core INTERFACE cxx_std_20)
target_include_directories(gs_core
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(gs_core INTERFACE
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wsign-conversion
        -Wshadow
    )
endif()

include(CTest)

if(BUILD_TESTING AND GS_BUILD_TESTS)
    add_executable(gs_build_smoke_tests
        tests/build_smoke_tests.cpp
    )
    target_link_libraries(gs_build_smoke_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.build_smoke COMMAND gs_build_smoke_tests)

    add_executable(gs_core_types_tests
        tests/core_types_tests.cpp
    )
    target_link_libraries(gs_core_types_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.core_types COMMAND gs_core_types_tests)

    add_executable(gs_audio_bus_view_tests
        tests/audio_bus_view_tests.cpp
    )
    target_link_libraries(gs_audio_bus_view_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.audio_bus_views COMMAND gs_audio_bus_view_tests)

    add_executable(gs_render_capacity_tests
        tests/render_capacity_tests.cpp
    )
    target_link_libraries(gs_render_capacity_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.render_capacity COMMAND gs_render_capacity_tests)

    add_executable(gs_process_block_view_tests
        tests/process_block_view_tests.cpp
    )
    target_link_libraries(gs_process_block_view_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.process_block_views COMMAND gs_process_block_view_tests)
endif()
