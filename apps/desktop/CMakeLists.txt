include("${PROJECT_SOURCE_DIR}/cmake/DesktopLibraries.cmake")

# The window is a library, so that the tests can use it.
add_library(thalweg_desktop STATIC MainWindow.cpp)
add_library(thalweg::desktop ALIAS thalweg_desktop)

target_include_directories(thalweg_desktop PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(
    thalweg_desktop
    PUBLIC
        thalweg::core
        Qt6::Widgets
        VTK::GUISupportQt
        VTK::InteractionStyle
        VTK::RenderingCore
        VTK::RenderingOpenGL2
    PRIVATE thalweg_warnings)
vtk_module_autoinit(
    TARGETS thalweg_desktop
    MODULES VTK::GUISupportQt VTK::InteractionStyle VTK::RenderingOpenGL2)

add_executable(thalweg-desktop main.cpp)
set_target_properties(thalweg-desktop PROPERTIES WIN32_EXECUTABLE ON)
target_link_libraries(thalweg-desktop PRIVATE thalweg::desktop thalweg_warnings)

# vcpkg copies the DLLs next to the program, but not the plugin that lets Qt open a window.
if(WIN32)
    add_custom_command(
        TARGET thalweg-desktop
        POST_BUILD
        COMMAND
            "${CMAKE_COMMAND}" -E copy_if_different
            "$<TARGET_FILE:Qt6::QWindowsIntegrationPlugin>"
            "$<TARGET_FILE_DIR:thalweg-desktop>/platforms/$<TARGET_FILE_NAME:Qt6::QWindowsIntegrationPlugin>"
        VERBATIM)
endif()
