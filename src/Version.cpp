// SPDX-License-Identifier: GPL-3.0-or-later WITH AdditionRef-Thalweg-CUDA-exception
#include <thalweg/Version.h>

namespace thalweg
{

std::string_view version() noexcept
{
    // Set by src/CMakeLists.txt, so the number is written in one place.
    return THALWEG_VERSION;
}

std::string_view researchNotice() noexcept
{
    return "Research use only";
}

} // namespace thalweg
