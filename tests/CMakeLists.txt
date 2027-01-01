find_package(GTest CONFIG REQUIRED)
include(GoogleTest)

add_executable(thalweg_tests VersionTests.cpp)
target_link_libraries(thalweg_tests PRIVATE thalweg::core thalweg_warnings GTest::gtest_main)
target_compile_definitions(
    thalweg_tests PRIVATE THALWEG_EXPECTED_VERSION="${PROJECT_VERSION}")
gtest_discover_tests(thalweg_tests)

# Runs the command line program and checks its exit code and output.
function(add_cli_test name options expected_exit expected_text)
    add_test(
        NAME "Cli.${name}"
        COMMAND
            "${CMAKE_COMMAND}" "-DPROGRAM=$<TARGET_FILE:thalweg>" "-DOPTIONS=${options}"
            "-DEXPECTED_EXIT=${expected_exit}" "-DEXPECTED_TEXT=${expected_text}" -P
            "${CMAKE_CURRENT_SOURCE_DIR}/CheckCli.cmake")
endfunction()

add_cli_test(VersionShowsVersion "--version" 0 "Thalweg ${PROJECT_VERSION}")
add_cli_test(VersionShowsNotice "--version" 0 "Research use only")
add_cli_test(HelpShowsUsage "--help" 0 "Usage: thalweg")
add_cli_test(NoOptionShowsHelp "" 0 "Usage: thalweg")
add_cli_test(RejectsUnknownOption "--unknown" 2 "unknown option")
add_cli_test(RejectsSecondOption "--version --help" 2 "too many options")

add_subdirectory(libraries)

if(THALWEG_WITH_QT)
    add_subdirectory(desktop)
endif()

if(THALWEG_WITH_CUDA)
    add_subdirectory(cuda)
endif()
