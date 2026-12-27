# 0012. Build tools and pinned versions

**Status:** approved, 27 December 2026

**Decision:**

- vcpkg is pinned to release 2026.10.16, which provides GoogleTest 1.18.0.
- clang-format 21.1.8 and clang-tidy 21.1.6 are installed from PyPI with `requirements-dev.txt`.
- Windows uses the Visual Studio 2022 generator and the vcpkg `x64-windows` setting, which builds DLLs. Linux uses Ninja and GCC.
- `thalweg_core` is a static library.
- The command line reads its two options with our own code until real commands arrive.
- The first version number is 0.1.0.

**Why:** One command installs the same style tools on every machine. DLLs suit Qt, which must be linked dynamically. Two options do not justify a parsing library.

**Alternatives considered:** LLVM's own packages, which install differently on each system. Static Windows libraries, which conflict with dynamic Qt. CLI11 for the command line.

**Consequences:** The PyPI tools are packaged by volunteers, not by LLVM. They are used only in development. A Windows release must include its DLLs. Changing the DLL choice later means recompiling ITK, VTK and Qt.
