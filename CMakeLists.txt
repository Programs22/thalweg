cmake_minimum_required(VERSION 3.28)

option(THALWEG_BUILD_TESTS "Build the tests, which need GoogleTest" ON)

# vcpkg reads this list inside project(), so it must be set first.
if(THALWEG_BUILD_TESTS)
    list(APPEND VCPKG_MANIFEST_FEATURES "tests")
endif()

project(thalweg VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)

include(cmake/Warnings.cmake)

add_subdirectory(src)
add_subdirectory(apps/cli)

if(THALWEG_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
