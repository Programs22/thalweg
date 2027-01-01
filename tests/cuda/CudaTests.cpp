// SPDX-License-Identifier: GPL-3.0-or-later WITH AdditionRef-Thalweg-CUDA-exception
#include <CudaError.h>
#include <Device.h>
#include <ScaleAdd.h>
#include <gtest/gtest.h>

using namespace thalweg;

// These tests need an NVIDIA GPU, so they run on the laptop and not on GitHub.

TEST(CudaDevice, HasANameAndMemory)
{
    const cuda::Device device = cuda::findDevice();

    EXPECT_FALSE(device.name.empty());
    EXPECT_GT(device.freeMemoryBytes, 0U);
    EXPECT_LE(device.freeMemoryBytes, device.memoryBytes);
}

TEST(CudaScaleAdd, MatchesTheCpu)
{
    // Not a multiple of the 256 threads in a block, so the last block is only partly used.
    const auto input = cuda::makeScaleAddInput(100'003);
    const auto results = cuda::scaleAdd(input);

    EXPECT_EQ(results.size(), input.x.size());
    EXPECT_EQ(cuda::countWrong(input, results), 0U);
}

TEST(CudaScaleAdd, RejectsInputOfDifferentSizes)
{
    auto input = cuda::makeScaleAddInput(10);
    input.y.pop_back();

    EXPECT_THROW((void)cuda::scaleAdd(input), cuda::CudaError);
}

TEST(CudaScaleAdd, RejectsEmptyInput)
{
    EXPECT_THROW((void)cuda::scaleAdd(cuda::makeScaleAddInput(0)), cuda::CudaError);
}

// Proves that the check itself can fail.
TEST(CudaScaleAdd, CountsWrongAndMissingResults)
{
    const auto input = cuda::makeScaleAddInput(1000);
    auto results = cuda::scaleAdd(input);
    results[500] *= 1.00001F;
    results.pop_back();

    EXPECT_EQ(cuda::countWrong(input, results), 2U);
}
