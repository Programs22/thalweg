// SPDX-License-Identifier: GPL-3.0-or-later WITH AdditionRef-Thalweg-CUDA-exception
#pragma once

#include <stdexcept>

namespace thalweg
{

/// Base type of every exception that Thalweg throws.
class Error : public std::runtime_error
{
public:
    using std::runtime_error::runtime_error;
};

} // namespace thalweg
