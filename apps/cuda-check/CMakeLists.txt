add_executable(thalweg-cuda-check main.cpp)
target_link_libraries(thalweg-cuda-check PRIVATE thalweg::cuda thalweg_warnings)
