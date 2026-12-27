// SPDX-License-Identifier: GPL-3.0-or-later WITH AdditionRef-Thalweg-CUDA-exception
#pragma once

#include <string_view>

namespace thalweg
{

/// Returns the Thalweg version, such as "0.1.0".
[[nodiscard]] std::string_view version() noexcept;

/// Returns the notice that every program and export must show.
[[nodiscard]] std::string_view researchNotice() noexcept;

} // namespace thalweg
