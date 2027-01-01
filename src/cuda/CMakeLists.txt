# CUDA code. Its headers are private to Thalweg, so nothing here reaches the core library.
add_library(thalweg_cuda STATIC Device.cpp ScaleAdd.cpp ScaleAdd.cu)
add_library(thalweg::cuda ALIAS thalweg_cuda)

target_include_directories(thalweg_cuda PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_features(thalweg_cuda PUBLIC cxx_std_20 PRIVATE cuda_std_20)
target_link_libraries(thalweg_cuda PUBLIC thalweg::core CUDA::cudart PRIVATE thalweg_warnings)
