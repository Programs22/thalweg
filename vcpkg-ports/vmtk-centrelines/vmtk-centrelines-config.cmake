include(CMakeFindDependencyMacro)
find_dependency(
    VTK 9.3 CONFIG
    COMPONENTS CommonComputationalGeometry CommonCore CommonDataModel CommonExecutionModel FiltersCore)
include("${CMAKE_CURRENT_LIST_DIR}/vmtk-centrelines-targets.cmake")
