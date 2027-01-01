// SPDX-License-Identifier: GPL-3.0-or-later WITH AdditionRef-Thalweg-CUDA-exception
#pragma once

#include <cstddef>
#include <string>

namespace thalweg::cuda
{

/// Describes the GPU that CUDA uses by default.
struct Device
{
    std::string name;
    std::size_t memoryBytes = 0;
    std::size_t freeMemoryBytes = 0;
    /// CUDA version that the program was compiled with, such as "13.4".
    std::string toolkitVersion;
    /// Newest CUDA version that the installed driver fully supports.
    std::string driverVersion;
};

/// @throws CudaError if there is no usable GPU.
[[nodiscard]] Device findDevice();

} // namespace thalweg::cuda
