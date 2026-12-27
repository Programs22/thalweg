// SPDX-License-Identifier: GPL-3.0-or-later WITH AdditionRef-Thalweg-CUDA-exception
#include <thalweg/Version.h>

#include <cstddef>
#include <iostream>
#include <span>
#include <string_view>

namespace
{

constexpr int kSuccess = 0;
constexpr int kUsageError = 2;

void printVersion()
{
    std::cout << "Thalweg " << thalweg::version() << '\n' << thalweg::researchNotice() << '\n';
}

void printHelp(std::ostream& stream)
{
    stream << "Usage: thalweg [--version | --help]\n"
              "  --version  Show the version\n"
              "  --help     Show this help\n";
}

int rejectArguments()
{
    std::cerr << "thalweg: unknown option or too many options\n";
    printHelp(std::cerr);
    return kUsageError;
}

int run(std::span<char* const> options)
{
    if (options.size() > 1)
        return rejectArguments();

    const std::string_view option = options.empty() ? "--help" : options.front();

    if (option != "--version" && option != "--help")
        return rejectArguments();

    printVersion();

    if (option == "--help")
        printHelp(std::cout);

    return kSuccess;
}

} // namespace

int main(int argc, char* argv[])
{
    // The first argument is the program name. A caller may leave even that out.
    const std::span<char* const> arguments(argv, static_cast<std::size_t>(argc));
    return run(arguments.empty() ? arguments : arguments.subspan(1));
}
