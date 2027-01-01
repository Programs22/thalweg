include("${PROJECT_SOURCE_DIR}/cmake/DesktopLibraries.cmake")

add_executable(thalweg_desktop_tests MainWindowTests.cpp)
target_link_libraries(
    thalweg_desktop_tests PRIVATE thalweg::desktop thalweg_warnings GTest::gtest_main)
qt_import_plugins(thalweg_desktop_tests INCLUDE Qt6::QOffscreenIntegrationPlugin)

set(qt_plugin_dir
    "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/$<$<CONFIG:Debug>:debug/>Qt6/plugins")
# The first start is slow, because Windows checks every new DLL.
gtest_discover_tests(
    thalweg_desktop_tests
    DISCOVERY_TIMEOUT 60
    PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
        ENVIRONMENT_MODIFICATION "QT_PLUGIN_PATH=set:${qt_plugin_dir}")
