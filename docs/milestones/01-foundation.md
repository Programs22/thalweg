# Milestone 1: foundation

**Goal:** the empty app and core library build on Windows and Linux, tests run automatically, and a CUDA test program works on the laptop.

The milestone has three parts, each with its own pull request. No scan loading, segmentation or solver code belongs here.

## Part A: core and tests (cloud session)

- CMake project with presets for Linux (GCC) and Windows (Visual Studio 2022)
- `thalweg_core` library with a version function and no external dependencies
- `thalweg` command line program that prints its version and "Research use only"
- GoogleTest suite, with GoogleTest from a pinned vcpkg manifest
- GitHub Actions that build and test the core on Linux and Windows
- A GitHub Actions job that runs clang-format and clang-tidy, pinned to version 21, as set out in the [coding style](../coding-style.md)

**Done when:** a fresh clone builds and passes its tests with the documented commands, and all GitHub Actions jobs pass.

## Part B: large libraries (cloud session, then laptop)

- Check that the pinned vcpkg version builds ITK 5.4, VTK 9.3.0 and Qt 6 together, and report any mismatch to the owner before working around it
- Add them as optional features, so the core still builds without them
- Choose a caching method, because these libraries are slow to compile, and propose it to the owner

**Done when:** a small test uses each library, and the core still builds without them.

## Part C: laptop checks (local session on Windows)

- A Qt window with an empty VTK view and the "Research use only" notice
- A CUDA test program that reports the GPU name and memory, runs a small calculation and checks the result
- A VMTK build without TetGen that finds the centreline of a generated curved tube

**Done when:** all three run on the laptop, and the GPU memory is recorded in `PROGRESS.md`.
