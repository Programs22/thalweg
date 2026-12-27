add_executable(thalweg main.cpp)
target_link_libraries(thalweg PRIVATE thalweg::core thalweg_warnings)
