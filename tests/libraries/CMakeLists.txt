# One small test per optional library, and one program that links all of them together.

# vcpkg does not copy Qt's plugins next to the programs, so the tests are told where to find them.
set(qt_plugin_dir
    "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/$<$<CONFIG:Debug>:debug/>Qt6/plugins")

# Adds a test program, with "prefix" in front of each test name.
function(add_library_test target prefix)
    add_executable(${target} ${ARGN})
    target_link_libraries(${target} PRIVATE thalweg::core thalweg_warnings GTest::gtest_main)
    # The first start is slow, because Windows checks every new DLL.
    gtest_discover_tests(
        ${target}
        TEST_PREFIX "${prefix}"
        DISCOVERY_TIMEOUT 60
        PROPERTIES
            ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
            ENVIRONMENT_MODIFICATION "QT_PLUGIN_PATH=set:${qt_plugin_dir}")
endfunction()

# ITK headers are marked as system headers, so our warning flags skip them.
function(link_itk target)
    target_include_directories(${target} SYSTEM PRIVATE ${ITK_INCLUDE_DIRS})
    target_link_libraries(${target} PRIVATE ${ITK_LIBRARIES})
endfunction()

function(link_vtk target)
    target_link_libraries(
        ${target} PRIVATE VTK::CommonCore VTK::FiltersCore VTK::FiltersSources VTK::IOHDF)
endfunction()

function(link_qt target)
    target_link_libraries(
        ${target} PRIVATE Qt6::Widgets VTK::GUISupportQt VTK::RenderingOpenGL2)
    vtk_module_autoinit(TARGETS ${target} MODULES VTK::GUISupportQt VTK::RenderingOpenGL2)
    qt_import_plugins(${target} INCLUDE Qt6::QOffscreenIntegrationPlugin)
endfunction()

if(THALWEG_WITH_ITK)
    find_package(ITK 5.4 CONFIG REQUIRED COMPONENTS ITKCommon ITKThresholding)
    add_library_test(thalweg_itk_tests "" ItkTests.cpp)
    link_itk(thalweg_itk_tests)
endif()

if(THALWEG_WITH_VTK)
    find_package(VTK 9.3 CONFIG REQUIRED COMPONENTS CommonCore FiltersCore FiltersSources IOHDF)
    add_library_test(thalweg_vtk_tests "" VtkTests.cpp)
    link_vtk(thalweg_vtk_tests)
endif()

if(THALWEG_WITH_QT)
    find_package(Qt6 CONFIG REQUIRED COMPONENTS Widgets)
    find_package(VTK 9.3 CONFIG REQUIRED COMPONENTS GUISupportQt RenderingOpenGL2)
    add_library_test(thalweg_qt_tests "" QtTests.cpp)
    link_qt(thalweg_qt_tests)
endif()

if(THALWEG_WITH_VMTK)
    find_package(vmtk-centrelines 1.5 CONFIG REQUIRED)
    add_library_test(thalweg_vmtk_tests "" VmtkTests.cpp)
    target_link_libraries(thalweg_vmtk_tests PRIVATE vmtk::centrelines)
endif()

if(THALWEG_WITH_ITK AND THALWEG_WITH_VTK AND THALWEG_WITH_QT)
    add_library_test(thalweg_combined_tests "Combined." ItkTests.cpp VtkTests.cpp QtTests.cpp)
    link_itk(thalweg_combined_tests)
    link_vtk(thalweg_combined_tests)
    link_qt(thalweg_combined_tests)

    if(THALWEG_WITH_VMTK)
        target_sources(thalweg_combined_tests PRIVATE VmtkTests.cpp)
        target_link_libraries(thalweg_combined_tests PRIVATE vmtk::centrelines)
    endif()
endif()
