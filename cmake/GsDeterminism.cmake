# Floating-point compiler constraints for reproducible future offline rendering.
# These flags constrain compiler transformations only; they do not prove engine determinism.
add_library(gs_determinism INTERFACE)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(gs_determinism INTERFACE -ffp-contract=off)
endif()

set(_gs_forbidden_fp_flags
    "-ffast-math"
    "-Ofast"
    "-funsafe-math-optimizations"
    "-freciprocal-math"
    "-fassociative-math"
    "-ffinite-math-only"
)

foreach(_scope IN ITEMS "" "_DEBUG" "_RELEASE" "_RELWITHDEBINFO" "_MINSIZEREL")
    set(_flags "${CMAKE_CXX_FLAGS${_scope}}")
    foreach(_bad IN LISTS _gs_forbidden_fp_flags)
        string(FIND "${_flags}" "${_bad}" _found)
        if(NOT _found EQUAL -1)
            message(FATAL_ERROR
                "GS: '${_bad}' found in CMAKE_CXX_FLAGS${_scope}. Fast-math style flags are refused "
                "because they can invalidate deterministic floating-point behavior.")
        endif()
    endforeach()
endforeach()
