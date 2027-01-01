# Warning flags for our own targets only, as set out in docs/coding-style.md.
add_library(thalweg_warnings INTERFACE)

if(MSVC)
    target_compile_options(
        thalweg_warnings
        INTERFACE
            "$<$<COMPILE_LANGUAGE:CXX>:/W4;/WX>"
            # nvcc passes these to the Visual Studio compiler, and checks its own warnings too.
            "$<$<COMPILE_LANGUAGE:CUDA>:-Xcompiler=/W4;-Xcompiler=/WX;-Werror=all-warnings>")
else()
    target_compile_options(
        thalweg_warnings INTERFACE -Wall -Wextra -Wpedantic -Wconversion -Werror)
endif()
