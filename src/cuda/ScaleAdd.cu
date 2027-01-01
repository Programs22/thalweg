// SPDX-License-Identifier: GPL-3.0-or-later WITH AdditionRef-Thalweg-CUDA-exception
#include "CudaError.h"
#include "ScaleAdd.h"

#include <cuda_runtime.h>

#include <limits>
#include <memory>

namespace thalweg::cuda
{

// Outside the unnamed namespace, because nvcc generates code with warning C4211 for a hidden
// kernel.
__global__ void scaleAddKernel(float scale, const float* x, float* y, int count)
{
    const int i = blockIdx.x * blockDim.x + threadIdx.x;

    if (i < count)
        y[i] = scale * x[i] + y[i];
}

namespace
{

constexpr int kThreadsPerBlock = 256;

struct FreeDeviceMemory
{
    // A failure is ignored, because a destructor must not throw.
    void operator()(float* memory) const
    {
        cudaFree(memory);
    }
};

using DeviceArray = std::unique_ptr<float[], FreeDeviceMemory>;

DeviceArray copyToDevice(const std::vector<float>& values)
{
    const std::size_t sizeBytes = values.size() * sizeof(float);
    float* memory = nullptr;
    requireSuccess(cudaMalloc(&memory, sizeBytes), "allocate GPU memory");

    DeviceArray array(memory);
    requireSuccess(cudaMemcpy(memory, values.data(), sizeBytes, cudaMemcpyHostToDevice),
                   "copy data to the GPU");
    return array;
}

std::vector<float> copyToHost(const DeviceArray& array, std::size_t count)
{
    std::vector<float> values(count);
    requireSuccess(
        cudaMemcpy(values.data(), array.get(), count * sizeof(float), cudaMemcpyDeviceToHost),
        "copy data from the GPU");
    return values;
}

void requireValidSize(const ScaleAddInput& input)
{
    // The kernel counts with int, and the last block may run past the end of the data.
    constexpr std::size_t kMaxCount = std::numeric_limits<int>::max() - kThreadsPerBlock;

    if (input.x.empty() || input.x.size() != input.y.size() || input.x.size() > kMaxCount)
        throw CudaError("The GPU calculation cannot use " + std::to_string(input.x.size()) +
                        " and " + std::to_string(input.y.size()) + " values");
}

} // namespace

std::vector<float> scaleAdd(const ScaleAddInput& input)
{
    requireValidSize(input);
    const int count = static_cast<int>(input.x.size());
    const int blocks = (count + kThreadsPerBlock - 1) / kThreadsPerBlock;

    const DeviceArray x = copyToDevice(input.x);
    const DeviceArray y = copyToDevice(input.y);

    scaleAddKernel<<<blocks, kThreadsPerBlock>>>(input.scale, x.get(), y.get(), count);
    requireSuccess(cudaGetLastError(), "start the calculation");
    requireSuccess(cudaDeviceSynchronize(), "finish the calculation");

    return copyToHost(y, input.x.size());
}

} // namespace thalweg::cuda
