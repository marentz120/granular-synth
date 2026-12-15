# Shared compiler warnings. Targets opt in explicitly through an INTERFACE target.
add_library(gs_warnings INTERFACE)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(gs_warnings INTERFACE
        -Wall
        -Wextra
        -Wpedantic
        -Wshadow
        -Wnon-virtual-dtor
        -Wold-style-cast
        -Wcast-align
        -Wunused
        -Woverloaded-virtual
        -Wdouble-promotion
        -Wformat=2
        -Wconversion
        -Wsign-conversion
    )

    if(GS_WERROR)
        target_compile_options(gs_warnings INTERFACE -Werror)
        message(STATUS "GS: warnings-as-errors ENABLED")
    else()
        message(STATUS "GS: warnings-as-errors disabled")
    endif()
endif()
