# Building Thalweg

## What you need

- Git, CMake 3.28 or newer, and Python 3 for the style tools
- **Windows:** Visual Studio 2022 with "Desktop development with C++"
- **Linux:** GCC 13 or newer, Ninja, `curl`, `zip`, `unzip`, `tar` and `pkg-config`

## Set up vcpkg once

vcpkg downloads and builds the libraries. Clone the pinned release outside the Thalweg folder.

Windows, in PowerShell:

```powershell
git clone --branch 2026.10.16 https://github.com/microsoft/vcpkg C:\dev\vcpkg
C:\dev\vcpkg\bootstrap-vcpkg.bat -disableMetrics
[Environment]::SetEnvironmentVariable("VCPKG_ROOT", "C:\dev\vcpkg", "User")
```

Then open a new, normal PowerShell window. The Visual Studio developer prompt can set `VCPKG_ROOT` to its own copy of vcpkg.

Linux:

```bash
git clone --branch 2026.10.16 https://github.com/microsoft/vcpkg ~/vcpkg
~/vcpkg/bootstrap-vcpkg.sh -disableMetrics
export VCPKG_ROOT=~/vcpkg
```

## Build and test

Run these in the Thalweg folder.

Windows:

```powershell
cmake --preset windows
cmake --build --preset windows-debug
ctest --preset windows-debug
```

For a release build, use `windows-release` in the last two commands.

Linux:

```bash
cmake --preset linux-debug
cmake --build --preset linux-debug
ctest --preset linux-debug
```

For a release build, use `linux-release` in all three commands.

## Build with ITK, VTK, Qt and VMTK

These libraries are optional and off by default. The first build compiles them, and later builds reuse the result.

On GitHub's machines, the first release build took 2.8 hours on Windows. On Linux it took 1.9 hours. A build that reuses the libraries took 3 minutes on Linux. The Windows presets also build debug libraries. On the laptop, with 6 jobs, that took about 2 hours.

On Windows, keep at least 60 GB free for the first build, because one Qt package alone used about 35 GB while it compiled. To limit the space and memory it uses, configure like this:

```powershell
$env:VCPKG_MAX_CONCURRENCY = 6
cmake --preset windows-full "-DVCPKG_INSTALL_OPTIONS=--clean-after-build;--x-buildtrees-root=$PWD/build/b"
```

Each has its own option: `THALWEG_WITH_ITK`, `THALWEG_WITH_VTK`, `THALWEG_WITH_QT` and `THALWEG_WITH_VMTK`. The presets below turn on all four.

Windows:

```powershell
cmake --preset windows-full
cmake --build --preset windows-full-debug
ctest --preset windows-full-debug
```

For a release build, use `windows-full-release` in the last two commands.

To open the window:

```powershell
build\windows-full\apps\desktop\Debug\thalweg-desktop.exe
```

Linux needs more system packages. On Ubuntu 24.04:

```bash
sudo apt-get install ninja-build autoconf autoconf-archive automake libtool \
  libxt-dev libgl1-mesa-dev libglu1-mesa-dev libegl1-mesa-dev \
  '^libxcb.*-dev' libx11-xcb-dev libxrender-dev libxi-dev \
  libxkbcommon-dev libxkbcommon-x11-dev
```

Then:

```bash
cmake --preset linux-full
cmake --build --preset linux-full
ctest --preset linux-full
```

The Linux preset builds in release mode only.

## Build with CUDA

This needs an NVIDIA GPU and the CUDA Toolkit 13.4. It is off by default, and GitHub does not build or test it.

```powershell
cmake --preset windows-cuda
cmake --build --preset windows-cuda-debug
ctest --preset windows-cuda-debug
```

For a release build, use `windows-cuda-release` in the last two commands. The preset builds for the RTX 30 series. For another GPU, set `CMAKE_CUDA_ARCHITECTURES`.

`thalweg-cuda-check` shows the GPU and its memory, and checks a small calculation:

```powershell
build\windows-cuda\apps\cuda-check\Debug\thalweg-cuda-check.exe
```

vcpkg runs one installation at a time. If another build is installing libraries, this one waits.

## Build without tests

The core library and command line program need no external libraries, so this works without vcpkg:

```bash
cmake -S . -B build/no-tests -DTHALWEG_BUILD_TESTS=OFF
cmake --build build/no-tests
```

## Check the style

Install the pinned tools in a virtual environment. On Linux:

```bash
python3 -m venv .venv
source .venv/bin/activate
pip install -r requirements-dev.txt
git ls-files '*.cpp' '*.h' '*.cu' | xargs clang-format --dry-run -Werror
git ls-files '*.cpp' ':!tests/libraries' ':!*desktop*' ':!*cuda*' | xargs clang-tidy --quiet -p build/linux-debug
```

clang-tidy needs the `linux-debug` preset to be configured first. The files in `tests/libraries`, `apps/desktop` and `tests/desktop` need the optional libraries, so check them with `-p build/linux-full` after configuring `linux-full`.

The Visual Studio generator does not write the file that clang-tidy reads, so on Windows run only clang-format:

```powershell
python -m venv .venv
.venv\Scripts\Activate.ps1
pip install -r requirements-dev.txt
clang-format --dry-run -Werror (git ls-files '*.cpp' '*.h' '*.cu')
```

GitHub has no CUDA Toolkit, so check the CUDA `.cpp` files with clang-tidy on Windows, after building the `windows-cuda` preset:

```powershell
clang-tidy --quiet (git ls-files '*cuda*.cpp') -- -std=c++20 -Iinclude -Isrc/cuda -isystem "$env:CUDA_PATH\include" -isystem build\windows-cuda\vcpkg_installed\x64-windows\include
```

clang-tidy does not check the `.cu` files, so keep them small.

GitHub Actions checks the style on every pull request. It checks the files that need the optional libraries with clang-tidy only in the full build.
