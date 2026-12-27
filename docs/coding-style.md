# Coding style

This guide applies to all C++ and CUDA code in Thalweg, whoever writes it. `.clang-format` and `.clang-tidy` enforce what tools can check. The rest is checked in review.

## In short

- Functions are `camelCase` and short. Aim for 20 lines; the limit is 40.
- Opening braces go on a new line. A single-line body has no braces.
- Leave a blank line after every `if`, `switch` and loop.
- Report failures with exceptions, never inside solver loops or GPU code.
- Use unit types in public functions, and unit suffixes on plain numbers.
- Comments explain why, not what.

```cpp
void Solver::run(int maxSteps)
{
    for (int step = 0; step < maxSteps; ++step)
    {
        collide();
        stream();

        if (isConverged())
            return;
    }

    throw SolverError("No steady flow after " + std::to_string(maxSteps) + " steps");
}
```

## Layout

Run clang-format before every commit. It sets 4 spaces, 100 characters per line and the brace positions.

**Braces**

- Leave braces out when the body is one line.
- Use braces when the body or the condition takes more than one line.
- If one branch of an `if`/`else` needs braces, give them to every branch.

**Blank lines** (checked in review, because clang-format cannot add them)

- Leave one after each `if`, `if`/`else` chain, `switch`, `for` and `while`.
- None is needed between the cases of a `switch`.
- None is needed before a closing brace.

```cpp
switch (method)
{
case CentrelineMethod::Vmtk:
    return vmtkCentreline(surface);
case CentrelineMethod::Native:
    return nativeCentreline(surface);
}
```

## Naming

| Item | Style | Example |
| --- | --- | --- |
| Class, struct, enum, alias | PascalCase | `VesselSurface` |
| Enum value | PascalCase | `CentrelineMethod::Vmtk` |
| Function, variable, parameter | camelCase | `volume()`, `cellCount` |
| Private or protected member | camelCase with `_` | `cellCount_` |
| Public struct member | camelCase | `radiusMm` |
| Constant at file or class level | `k` and PascalCase | `kMaxOutlets` |
| Namespace | lowercase | `thalweg::flow` |
| Macro, only if unavoidable | `THALWEG_` and capitals | `THALWEG_HOST_DEVICE` |
| File | Name of its main class | `VesselSurface.h`, `VesselSurface.cpp` |

- Keep function names to one to three words where possible. Let the class and parameters carry the context: `surface.smooth(passes)`, not `surface.applySmoothingToSurface(passes)`.
- Do not shorten words, except for units and common terms such as `id`, `dicom` and `cuda`.
- Start functions that answer yes or no with `is`, `has` or `can`.
- Use British spelling for our own names, such as `centreline`.

## Functions

- One function does one job. Split a longer one into private methods or helpers with clear names.
- Use at most 5 parameters. Group related ones in a struct.
- Use at most 3 levels of nesting. Return early instead of nesting deeper.
- Return results rather than filling output parameters.

## Errors

- Throw an exception type derived from `thalweg::Error`, such as `ImportError` or `SolverError`.
- Say what failed and with which value. Never include patient details.
- Convert ITK, VTK and VMTK errors to our types inside the module that uses the library.
- Catch only where the code can recover or tell the user: in the app and command line, or at the top of a background task. Never leave a `catch` empty.
- Solver loops and CUDA code do not throw. They return a status, and the calling code throws.
- Use `assert` for programming mistakes, never for bad input.

## Units

- Public functions take and return unit types, such as `Millimetres`.
- Plain numbers carry a suffix: `spacingMm`, `stressPa`, `volumeMm3`.
- Convert units only through named functions, never with a bare `1e-3`.
- Name values that have no unit clearly, such as `relaxationTime` in solver units.

```cpp
void Grid::setSpacing(Millimetres spacing)
{
    if (spacing.value() <= 0.0)
        throw SettingsError("Grid spacing must be positive");

    spacingMm_ = spacing.value();
}
```

## Types and ownership

- Use `std::unique_ptr` for ownership, and `std::shared_ptr` only when ownership is truly shared. Raw pointers and references never own.
- No `new` or `delete`. Qt objects with a parent are the one exception.
- Mark everything `const` that does not change, and single-argument constructors `explicit`.
- Use `auto` only when the type is obvious or long.
- Pass arrays as `std::span`.
- No `using namespace` in headers, and no mutable global state.

## Comments

- Document every public class and function with `///`: what it does, its units and what it throws.
- Inside functions, explain why. Do not repeat the code in words.
- Cite the paper, equation or decision record behind numerical code.
- Write `// TODO(#12): …` with a GitHub issue number.
- Commented-out code may stay if it is useful or likely to be needed again. Put a note above it that says why it is kept and when it would be used. Delete it when the note no longer holds.

```cpp
/// Sets the distance between grid points.
/// @throws SettingsError if the spacing is not positive.
void setSpacing(Millimetres spacing);

// Linear, not quadratic: more stable for this flow. See docs/architecture.md.
applyWallCondition(cells);

// Kept for comparison: the simpler wall method, used if the linear one proves unstable.
// applyHalfWayWall(cells);
```

## Files

- Use `#pragma once` in headers. Start every file with the SPDX line from `CLAUDE.md`.
- Include what you use. clang-format sorts the includes.
- Public headers contain no ITK, VTK, VMTK, Qt or CUDA types.

## Numerical and GPU code

- Never compare floating-point results with `==`. State the tolerance.
- Solver state is 32-bit. Use 64-bit for sums over many cells.
- Allocate memory before the time loop, never inside it.
- Share formulas between the CPU and CUDA solvers, so they cannot drift apart.
- Random sampling takes an explicit seed, which is saved with the case.

## Tests

- Name a test after the behaviour it proves: `TEST(Grid, RejectsZeroSpacing)`.
- Every bug fix comes with a test that failed before the fix.
- Numerical tests state where the expected value and tolerance come from.

## Automated checks

A pull request cannot be merged until these pass:

1. clang-format finds nothing to change.
2. The code compiles without warnings: `/W4 /WX` in Visual Studio, `-Wall -Wextra -Wpedantic -Wconversion -Werror` in GCC.
3. clang-tidy reports nothing.
4. All tests pass.

CI and developers use the same pinned versions of clang-format and clang-tidy. To silence a clang-tidy check on one line, name it and give the reason: `// NOLINT(check-name): reason`.

These checks cover our code only, not third-party headers.
