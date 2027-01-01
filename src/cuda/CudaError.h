// SPDX-License-Identifier: GPL-3.0-or-later WITH AdditionRef-Thalweg-CUDA-exception
#pragma once

#include <thalweg/Error.h>

#include <cuda_runtime.h>

#include <string>

namespace thalweg::cuda
{

/// Reports a failed CUDA call.
class CudaError : public Error
{
public:
    using Error::Error;
};

/// @throws CudaError if the status of a CUDA call is not success.
inline void requireSuccess(cudaError_t status, const std::string& action)
{
    if (status != cudaSuccess)
        throw CudaError("CUDA could not " + action + ": " + cudaGetErrorString(status));
}

} // namespace thalweg::cuda
