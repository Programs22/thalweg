# Thalweg: instructions for Claude

Thalweg turns a brain scan into a 3D aneurysm model, simulates its blood flow, and shows how uncertain each result is. Research use only.

## Start of every session

1. Read `PROGRESS.md`, then the current file in `docs/milestones/`.
2. Read `docs/architecture.md` and `docs/decisions/` before changing structure, libraries or numerical methods.

## Working with the owner

- The owner is an experienced C and C++ medical software engineer. Claude writes the code; the owner makes the decisions.
- Ask before choosing a new library, changing the architecture, or changing a numerical method or accuracy target. Give options with a recommendation, then record the approved choice in `docs/decisions/`.
- Never change an approved decision silently. If one turns out to be wrong, say so and propose a new record.

## Workflow

- Name each branch `claude/` followed by a short description of the feature or problem, such as `claude/optional-itk-vtk-qt`. Never use a random name.
- Work on a branch and open a pull request. Never push to `main`; the owner merges.
- Commit and push after each completed step, and update `PROGRESS.md` in the same push. Unpushed work can be lost.
- Keep each pull request small enough to review in one sitting.
- Report what was tested and what was not. Never describe something as working if it was not run.

## Hard rules

- Never commit patient data, scans, or anything from the owner's employer. Tests use generated shapes.
- Never add rupture prediction, diagnosis or treatment advice.
- Never loosen a test tolerance to make a test pass.
- Dependencies must be compatible with GPL v3. VMTK is built without TetGen.

## Architecture rules

- The core library never depends on Qt.
- ITK, VTK and VMTK types stay inside the modules that use them. Modules exchange plain data types.
- The CPU and CUDA solvers share one interface and the same tests. The project must build without CUDA.
- Long work runs off the interface thread and can be cancelled.
- Physical quantities state their units in the name or type. Grid spacing and blood properties are settings, not constants.

## Code

- C++20, CMake presets, vcpkg with pinned versions, GoogleTest.
- Windows uses Visual Studio 2022; Linux uses GCC. The core library must build on both.
- Follow `docs/coding-style.md`. Run clang-format and clang-tidy before every push.
- Keep functions short: aim for 20 lines, never over 40. Leave a blank line after every `if`, `switch` and loop; no tool checks this.
- Start each source file with `// SPDX-License-Identifier: GPL-3.0-or-later WITH AdditionRef-Thalweg-CUDA-exception`.
- Write documentation in short, plain sentences.
