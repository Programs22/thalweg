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
git ls-files '*.cpp' '*.h' | xargs clang-format --dry-run -Werror
git ls-files '*.cpp' | xargs clang-tidy --quiet -p build/linux-debug
```

clang-tidy needs the `linux-debug` preset to be configured first. The Visual Studio generator does not write the file that clang-tidy reads, so on Windows run only clang-format:

```powershell
python -m venv .venv
.venv\Scripts\Activate.ps1
pip install -r requirements-dev.txt
clang-format --dry-run -Werror (git ls-files '*.cpp' '*.h')
```

GitHub Actions runs both checks on every pull request.
