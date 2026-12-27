add_library(thalweg_core STATIC Version.cpp)
add_library(thalweg::core ALIAS thalweg_core)

target_include_directories(thalweg_core PUBLIC "${PROJECT_SOURCE_DIR}/include")
target_compile_features(thalweg_core PUBLIC cxx_std_20)
target_compile_definitions(thalweg_core PRIVATE THALWEG_VERSION="${PROJECT_VERSION}")
target_link_libraries(thalweg_core PRIVATE thalweg_warnings)
