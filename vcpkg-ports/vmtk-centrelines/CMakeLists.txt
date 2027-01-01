cmake_minimum_required(VERSION 3.28)
project(vmtk-centrelines VERSION "${VMTK_VERSION}" LANGUAGES CXX)

include(CMakePackageConfigHelpers)
include(GNUInstallDirs)

find_package(
    VTK 9.3 CONFIG REQUIRED
    COMPONENTS CommonComputationalGeometry CommonCore CommonDataModel CommonExecutionModel FiltersCore)

set(vmtk_dir "${CMAKE_CURRENT_SOURCE_DIR}/../vtkVmtk")
set(geometry_dir "${vmtk_dir}/ComputationalGeometry")
set(names
    CenterlineBranchExtractor
    CenterlineSphereDistance
    CenterlineSplittingAndGroupingFilter
    CenterlineUtilities
    InternalTetrahedraExtractor
    MinHeap
    NonManifoldFastMarching
    NonManifoldSteepestDescent
    PolyBallLine
    PolyDataCenterlines
    SimplifyVoronoiDiagram
    SteepestDescentLineTracer
    VoronoiDiagram3D)

set(sources "${vmtk_dir}/Common/vtkvmtkMath.cxx")
set(headers
    "${vmtk_dir}/Common/vtkvmtkConstants.h"
    "${vmtk_dir}/Common/vtkvmtkMath.h"
    "${vmtk_dir}/Common/vtkvmtkWin32Header.h"
    "${CMAKE_CURRENT_BINARY_DIR}/vtkvmtkConfigure.h")

foreach(name IN LISTS names)
    list(APPEND sources "${geometry_dir}/vtkvmtk${name}.cxx")
    list(APPEND headers "${geometry_dir}/vtkvmtk${name}.h")
endforeach()

configure_file("${vmtk_dir}/vtkvmtkConfigure.h.in" vtkvmtkConfigure.h @ONLY)

add_library(vmtk_centrelines STATIC ${sources})
set_target_properties(vmtk_centrelines PROPERTIES DEBUG_POSTFIX d EXPORT_NAME centrelines)
target_compile_features(vmtk_centrelines PUBLIC cxx_std_17)
target_include_directories(
    vmtk_centrelines
    PUBLIC
        "$<BUILD_INTERFACE:${vmtk_dir}/Common;${geometry_dir};${CMAKE_CURRENT_BINARY_DIR}>"
        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/vmtk>")
target_link_libraries(
    vmtk_centrelines
    PUBLIC
        VTK::CommonComputationalGeometry
        VTK::CommonCore
        VTK::CommonDataModel
        VTK::CommonExecutionModel
        VTK::FiltersCore)

install(TARGETS vmtk_centrelines EXPORT vmtk-centrelines-targets)
install(FILES ${headers} DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/vmtk")
install(
    EXPORT vmtk-centrelines-targets
    NAMESPACE vmtk::
    DESTINATION share/vmtk-centrelines)
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/vmtk-centrelines-config-version.cmake"
    COMPATIBILITY SameMinorVersion)
install(
    FILES vmtk-centrelines-config.cmake
          "${CMAKE_CURRENT_BINARY_DIR}/vmtk-centrelines-config-version.cmake"
    DESTINATION share/vmtk-centrelines)
