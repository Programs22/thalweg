cmake_minimum_required(VERSION 3.28)

option(THALWEG_BUILD_TESTS "Build the tests, which need GoogleTest" ON)
option(THALWEG_WITH_ITK "Build the parts that need ITK" OFF)
option(THALWEG_WITH_VTK "Build the parts that need VTK" OFF)
option(THALWEG_WITH_QT "Build the parts that need Qt and VTK" OFF)
option(THALWEG_WITH_VMTK "Build the parts that need VMTK and VTK" OFF)
option(THALWEG_WITH_CUDA "Build the parts that need the CUDA Toolkit" OFF)

# vcpkg reads this list inside project(), so it must be set first.
if(THALWEG_BUILD_TESTS)
    list(APPEND VCPKG_MANIFEST_FEATURES "tests")
endif()

if(THALWEG_WITH_ITK)
    list(APPEND VCPKG_MANIFEST_FEATURES "itk")
endif()

if(THALWEG_WITH_VTK)
    list(APPEND VCPKG_MANIFEST_FEATURES "vtk")
endif()

if(THALWEG_WITH_QT)
    list(APPEND VCPKG_MANIFEST_FEATURES "qt")
endif()

if(THALWEG_WITH_VMTK)
    list(APPEND VCPKG_MANIFEST_FEATURES "vmtk")
endif()

project(thalweg VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)

include(cmake/Warnings.cmake)

add_subdirectory(src)
add_subdirectory(apps/cli)

if(THALWEG_WITH_QT)
    # Found here, so that both the app and its tests can see the libraries.
    find_package(Qt6 CONFIG REQUIRED COMPONENTS Widgets)
    find_package(
        VTK 9.3 CONFIG REQUIRED
        COMPONENTS GUISupportQt InteractionStyle RenderingCore RenderingOpenGL2)
    add_subdirectory(apps/desktop)
endif()

if(THALWEG_WITH_CUDA)
    enable_language(CUDA)
    set(CMAKE_CUDA_EXTENSIONS OFF)
    find_package(CUDAToolkit 13.4 REQUIRED)
    add_subdirectory(src/cuda)
    add_subdirectory(apps/cuda-check)
endif()

if(THALWEG_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
