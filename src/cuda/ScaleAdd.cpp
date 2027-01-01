// SPDX-License-Identifier: GPL-3.0-or-later WITH AdditionRef-Thalweg-CUDA-exception
#include "ScaleAdd.h"

#include <cmath>
#include <limits>

namespace thalweg::cuda
{

namespace
{

bool isClose(float scale, float x, float y, float result)
{
    const double product = static_cast<double>(scale) * x;

    // The multiplication and the addition each round by at most half of epsilon.
    const double tolerance =
        std::numeric_limits<float>::epsilon() * (std::abs(product) + std::abs(y));

    return std::abs(result - (product + y)) <= tolerance;
}

} // namespace

ScaleAddInput makeScaleAddInput(std::size_t count)
{
    ScaleAddInput input{.scale = 1.1F, .x = std::vector<float>(count), .y = {}};
    input.y.resize(count);

    for (std::size_t i = 0; i < count; ++i)
    {
        input.x[i] = 0.1F * static_cast<float>(i % 1000);
        input.y[i] = 0.3F * static_cast<float>(i % 777);
    }

    return input;
}

std::size_t countWrong(const ScaleAddInput& input, std::span<const float> results)
{
    std::size_t wrong = 0;

    for (std::size_t i = 0; i < input.x.size(); ++i)
    {
        if (i >= results.size() || !isClose(input.scale, input.x[i], input.y[i], results[i]))
            ++wrong;
    }

    return wrong;
}

} // namespace thalweg::cuda
