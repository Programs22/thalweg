// SPDX-License-Identifier: GPL-3.0-or-later WITH AdditionRef-Thalweg-CUDA-exception
#include <thalweg/Version.h>

#include <Device.h>
#include <ScaleAdd.h>

#include <cstddef>
#include <cstdio>
#include <exception>
#include <iostream>

namespace
{

constexpr int kSuccess = 0;
constexpr int kFailure = 1;
constexpr std::size_t kValueCount = 1'000'000;
constexpr std::size_t kBytesPerMebibyte = 1'048'576;

void printDevice(const thalweg::cuda::Device& device)
{
    std::cout << "GPU:          " << device.name << '\n'
              << "Memory:       " << device.memoryBytes / kBytesPerMebibyte << " MiB, "
              << device.freeMemoryBytes / kBytesPerMebibyte << " MiB free\n"
              << "CUDA toolkit: " << device.toolkitVersion << '\n'
              << "CUDA driver:  " << device.driverVersion << '\n';
}

int checkCalculation()
{
    const auto input = thalweg::cuda::makeScaleAddInput(kValueCount);
    const std::size_t wrong = thalweg::cuda::countWrong(input, thalweg::cuda::scaleAdd(input));

    std::cout << "Calculation:  " << kValueCount - wrong << " of " << kValueCount
              << " results correct\n";
    return wrong == 0 ? kSuccess : kFailure;
}

} // namespace

int main()
{
    try
    {
        std::cout << "Thalweg " << thalweg::version() << " CUDA check\n"
                  << thalweg::researchNotice() << '\n';
        printDevice(thalweg::cuda::findDevice());
        return checkCalculation();
    }
    catch (const std::exception& error)
    {
        // Unlike std::cerr, this cannot throw.
        std::fprintf(stderr, "thalweg-cuda-check: %s\n", error.what());
        return kFailure;
    }
}
