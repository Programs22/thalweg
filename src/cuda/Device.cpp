// SPDX-License-Identifier: GPL-3.0-or-later WITH AdditionRef-Thalweg-CUDA-exception
#include "Device.h"

#include "CudaError.h"

#include <cuda_runtime.h>

namespace thalweg::cuda
{

namespace
{

/// CUDA stores version 13.4 as 13040.
std::string versionText(int version)
{
    return std::to_string(version / 1000) + "." + std::to_string(version % 1000 / 10);
}

} // namespace

Device findDevice()
{
    int id = 0;
    requireSuccess(cudaGetDevice(&id), "find a GPU");

    cudaDeviceProp properties{};
    requireSuccess(cudaGetDeviceProperties(&properties, id), "read the GPU properties");

    int driverVersion = 0;
    requireSuccess(cudaDriverGetVersion(&driverVersion), "read the driver version");

    Device device;
    device.name = properties.name;
    device.toolkitVersion = versionText(CUDART_VERSION);
    device.driverVersion = versionText(driverVersion);
    requireSuccess(cudaMemGetInfo(&device.freeMemoryBytes, &device.memoryBytes),
                   "read the GPU memory");
    return device;
}

} // namespace thalweg::cuda
