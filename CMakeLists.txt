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

# Shared, explicit compile policy. No audio framework or host SDK is introduced here.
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
target_link_libraries(gs_core
    INTERFACE
        gs_warnings
        gs_determinism
)

include(CTest)

if(BUILD_TESTING AND GS_BUILD_TESTS)
    add_executable(gs_build_smoke_tests
        tests/build_smoke_tests.cpp
    )
    target_link_libraries(gs_build_smoke_tests PRIVATE GranularSynth::Core)
    add_test(NAME gs.build_smoke COMMAND gs_build_smoke_tests)

    # Test-only global new/delete instrumentation. This is not production code and is
    # not a proof of real-time safety; see tests/support/include/gs/test/RtGuard.h.
    add_executable(gs_rt_guard_tests
        tests/rt_guard_tests.cpp
        tests/support/src/RtGuard.cpp
    )
    target_include_directories(gs_rt_guard_tests PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/support/include"
    )
    target_link_libraries(gs_rt_guard_tests PRIVATE gs_warnings gs_determinism)
    add_test(NAME gs.rt_guard COMMAND gs_rt_guard_tests)

    # Mechanical include scan of the public framework-independent core. This is a
    # guard against accidental framework/host coupling, not a linker-level proof.
    add_test(NAME gs.no_framework_in_core
        COMMAND ${CMAKE_COMMAND}
            -D "GS_GUARD_DIR=${CMAKE_CURRENT_SOURCE_DIR}/include"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/GsNoFrameworkGuard.cmake"
    )
endif()
