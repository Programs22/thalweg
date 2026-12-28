# Progress

Update this file after every completed step, so that a new session can continue from here.

**Current milestone:** 1, foundation ([details](docs/milestones/01-foundation.md))

## Done

- Architecture v0.1 and decisions 0001 to 0010 approved (27 December 2026)
- Coding style agreed, with clang-format and clang-tidy settings (decision 0011)
- Build tools and VTK 9.3.0 agreed (decisions 0012 and 0013)
- Milestone 1, part A, step 1: core library and CMake presets
- Milestone 1, part A, step 2: `thalweg` command line program
- Milestone 1, part A, step 3: GoogleTest suite and command line tests
- Milestone 1, part A, step 4: GitHub Actions jobs and [build instructions](docs/building.md)
- Milestone 1, part A merged
- Milestone 1, part B, step 1: branch naming rule and decision 0014
- Milestone 1, part B, steps 2 to 4: ITK 5.4.4, VTK 9.3.0 and Qt 6.11.2 build together on Linux and Windows, and all 16 tests pass
- Milestone 1, part B, step 5: [licence check](docs/licences.md), build times and cache sizes
- Milestone 1, part B, step 6: GitHub Actions full build

## Next

- Owner reviews the part B pull request
- Milestone 1, part C: laptop checks

## Open questions

- vcpkg's ITK brings in the Triangle routine, whose licence limits commercial use. Decide what to do before releasing a program that uses ITK. See [licences](docs/licences.md).
- Cloud sessions cannot build ITK, VTK or Qt: the network policy blocks `sqlite.org` and `ftp.gnu.org`, which vcpkg downloads from. GitHub Actions builds them instead.
- Caching for cloud sessions needs a decision. The compiled libraries take about 0.8 GB on Linux and 1.3 GB on Windows. Proposal: publish the Linux ones as a GitHub release, which cloud sessions can download, once the Triangle question is settled. Until then, use GitHub Actions.
- Debug builds of ITK, VTK and Qt on Windows are untested until part C.
- VTK 9.3.0 cannot write VTKHDF files. Choose how to write flow results before saved cases are built.
- The VMTK trial must be repeated with VTK 9.3.0 (part C).
- Accuracy targets other than wall stress in a straight tube are proposals and need the owner's approval.
- The licences of both datasets must be confirmed before download.
- GPU memory (assumed 4 GB) and solver speed must be measured on the laptop.
- CUDA must be tested on the laptop's Windows build 26300.
