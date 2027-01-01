add_executable(thalweg_cuda_tests CudaTests.cpp)
target_link_libraries(
    thalweg_cuda_tests PRIVATE thalweg::cuda thalweg_warnings GTest::gtest_main)
gtest_discover_tests(thalweg_cuda_tests)

add_test(NAME Cuda.CheckProgramSucceeds COMMAND thalweg-cuda-check)
