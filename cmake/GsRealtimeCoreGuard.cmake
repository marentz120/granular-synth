# Mechanical source guard for APIs that are incompatible with the Render contract.
# This is a conservative token scan, not a complete real-time-safety proof.
# It does not detect indirect calls, aliases, platform APIs, syscalls or unbounded algorithms.

if(NOT DEFINED GS_GUARD_DIR)
    message(FATAL_ERROR "GsRealtimeCoreGuard: GS_GUARD_DIR must be defined")
endif()
if(NOT IS_DIRECTORY "${GS_GUARD_DIR}")
    message(FATAL_ERROR "GsRealtimeCoreGuard: '${GS_GUARD_DIR}' is not a directory")
endif()

set(GS_FORBIDDEN_RENDER_TOKENS
    "std::mutex"
    "std::recursive_mutex"
    "std::shared_mutex"
    "std::shared_lock"
    "std::condition_variable_any"
    "std::jthread"
    "std::barrier"
    "std::latch"
    "std::counting_semaphore"
    "std::timed_mutex"
    "std::condition_variable"
    "std::lock_guard"
    "std::unique_lock"
    "std::scoped_lock"
    "std::thread"
    "std::async"
    "std::future"
    "std::promise"
    "std::atomic_wait"
    "std::atomic_notify_one"
    "std::atomic_notify_all"
    "operator new"
    "operator delete"
    "aligned_alloc[ \\t]*\\("
    "posix_memalign[ \\t]*\\("
    "openlog[ \\t]*\\("
    "syslog[ \\t]*\\("
    "closelog[ \\t]*\\("
    "std::filesystem"
    "std::ifstream"
    "std::ofstream"
    "std::fstream"
    "std::cout"
    "std::cerr"
    "std::clog"
    "std::cin"
    "std::this_thread::sleep_for"
    "std::this_thread::sleep_until"
    "std::this_thread::yield"
    "malloc[ \\t]*\\("
    "calloc[ \\t]*\\("
    "realloc[ \\t]*\\("
    "free[ \\t]*\\("
    "fopen[ \\t]*\\("
    "fread[ \\t]*\\("
    "fwrite[ \\t]*\\("
    "printf[ \\t]*\\("
    "fprintf[ \\t]*\\("
    "perror[ \\t]*\\("
)

file(GLOB_RECURSE _gs_sources
    "${GS_GUARD_DIR}/granular/core/*.h"
    "${GS_GUARD_DIR}/granular/core/*.hpp"
    "${GS_GUARD_DIR}/granular/core/*.cpp"
    "${GS_GUARD_DIR}/granular/engine/*.h"
    "${GS_GUARD_DIR}/granular/engine/*.hpp"
    "${GS_GUARD_DIR}/granular/engine/*.cpp"
)

set(_gs_violations "")
foreach(_file IN LISTS _gs_sources)
    foreach(_bad IN LISTS GS_FORBIDDEN_RENDER_TOKENS)
        file(STRINGS "${_file}" _matches REGEX "${_bad}")
        foreach(_line IN LISTS _matches)
            list(APPEND _gs_violations "${_file}: ${_line} [matched '${_bad}']")
        endforeach()
    endforeach()
endforeach()

list(LENGTH _gs_sources _gs_file_count)
if(_gs_violations)
    message("GsRealtimeCoreGuard: forbidden Render API token detected")
    foreach(_violation IN LISTS _gs_violations)
        message("  ${_violation}")
    endforeach()
    message(FATAL_ERROR "Render core must not introduce blocking, I/O or allocation APIs.")
endif()

message(STATUS "GsRealtimeCoreGuard: OK — ${_gs_file_count} production core source file(s) scanned")
