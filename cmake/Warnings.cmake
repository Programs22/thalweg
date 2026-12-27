# Warning flags for our own targets only, as set out in docs/coding-style.md.
add_library(thalweg_warnings INTERFACE)

if(MSVC)
    target_compile_options(thalweg_warnings INTERFACE /W4 /WX)
else()
    target_compile_options(
        thalweg_warnings INTERFACE -Wall -Wextra -Wpedantic -Wconversion -Werror)
endif()
