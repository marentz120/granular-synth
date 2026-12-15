# Mechanical include-text guard for the framework-independent core.
# This is not a linker-level proof and does not authorize any framework choice.

if(NOT DEFINED GS_GUARD_DIR)
    message(FATAL_ERROR "GsNoFrameworkGuard: GS_GUARD_DIR must be defined")
endif()
if(NOT IS_DIRECTORY "${GS_GUARD_DIR}")
    message(FATAL_ERROR "GsNoFrameworkGuard: '${GS_GUARD_DIR}' is not a directory")
endif()

set(GS_FORBIDDEN_INCLUDES
    "JuceHeader.h"
    "juce_"
    "<juce"
    "AudioToolbox/"
    "AudioUnit/"
    "CoreAudio/"
    "AVFoundation/"
    "pluginterfaces/"
    "public.sdk/"
    "clap/"
    "IPlug"
)

file(GLOB_RECURSE _gs_sources
    "${GS_GUARD_DIR}/*.h"
    "${GS_GUARD_DIR}/*.hpp"
    "${GS_GUARD_DIR}/*.cpp"
)

set(_gs_violations "")
foreach(_file IN LISTS _gs_sources)
    file(STRINGS "${_file}" _include_lines REGEX "^[ \t]*#[ \t]*include")
    foreach(_line IN LISTS _include_lines)
        foreach(_bad IN LISTS GS_FORBIDDEN_INCLUDES)
            string(FIND "${_line}" "${_bad}" _found)
            if(NOT _found EQUAL -1)
                list(APPEND _gs_violations "${_file}: ${_line} [matched '${_bad}']")
            endif()
        endforeach()
    endforeach()
endforeach()

list(LENGTH _gs_sources _gs_file_count)
if(_gs_violations)
    message("GsNoFrameworkGuard: forbidden dependency include detected")
    foreach(_v IN LISTS _gs_violations)
        message("  ${_v}")
    endforeach()
    message(FATAL_ERROR "Core must remain framework-independent.")
endif()

message(STATUS "GsNoFrameworkGuard: OK — ${_gs_file_count} core source file(s) scanned")
