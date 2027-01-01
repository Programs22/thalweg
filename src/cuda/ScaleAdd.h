// SPDX-License-Identifier: GPL-3.0-or-later WITH AdditionRef-Thalweg-CUDA-exception
#pragma once

#include <cstddef>
#include <span>
#include <vector>

namespace thalweg::cuda
{

/// The input of a small calculation, scale * x + y, that shows whether the GPU works.
struct ScaleAddInput
{
    float scale = 0.0F;
    std::vector<float> x;
    std::vector<float> y;
};

/// Makes input whose results are not whole numbers, so that rounding is tested too.
[[nodiscard]] ScaleAddInput makeScaleAddInput(std::size_t count);

/// Calculates scale * x + y on the GPU.
/// @throws CudaError if a CUDA call fails, or if x and y are empty or differ in size.
[[nodiscard]] std::vector<float> scaleAdd(const ScaleAddInput& input);

/// Repeats the calculation on the CPU in 64-bit precision. Returns how many results are further
/// away than 32-bit rounding explains. A missing result counts as wrong.
[[nodiscard]] std::size_t countWrong(const ScaleAddInput& input, std::span<const float> results);

} // namespace thalweg::cuda
