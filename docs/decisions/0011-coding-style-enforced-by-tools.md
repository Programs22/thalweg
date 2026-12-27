# 0011. Coding style enforced by tools

**Status:** approved, 27 December 2026. The smaller defaults in the guide are approved when the pull request that adds it is merged.

**Decision:** One [coding style](../coding-style.md) for all code: camelCase functions, opening braces on a new line, 100 characters per line, short functions, exceptions for failures, and unit types in public functions. Formatting, compiler warnings and clang-tidy must pass before a merge.

**Why:** Claude Code sessions do not remember each other, and other engineers may join. Written rules and automatic checks keep the code consistent.

**Alternative considered:** Checks that only report. The project starts with no old code, so blocking checks cost little.

**Consequences:** clang-format and clang-tidy are pinned to version 21. Single-line bodies have no braces, so clang-tidy checks for misleading indentation. Blank lines after blocks are checked in review.
