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
- Milestone 1, part B merged
- Restricted Triangle and `rpoly` code removed from VXL (decision 0015); ITK still builds and all 16 tests pass on Linux and Windows
- Pull request for decision 0015 merged
- Milestone 1, part C, step 1: CUDA check. On the laptop, all 14 tests pass in debug and release
- Milestone 1, part C, step 2: ITK, VTK and Qt build in debug and release on the laptop, in about 2 hours
- Milestone 1, part C, step 3: Qt window with an empty VTK view and the research notice. It opens and closes on the laptop, and all 19 tests pass in debug and release
- Milestone 1, part C, step 4: VMTK 1.5.2 builds without TetGen and finds the centreline of a generated curved tube (decision 0016). The largest errors were 0.003 mm for the centreline and 0.007 mm for the radius. All 29 tests pass in debug and release on the laptop

## Laptop measurements

Measured on 1 January 2027 with `thalweg-cuda-check`, on Windows build 26300:

- **GPU:** NVIDIA GeForce RTX 3050 Laptop GPU
- **GPU memory:** 4 GB (4095 MiB), with 3305 MiB free while other apps were open
- **CUDA:** toolkit 13.4, driver 610.91, which supports CUDA 13.3. The check works with this pair.

## Next

- The owner reviews and merges the CUDA pull request, then the Qt window pull request, then the VMTK pull request. Milestone 1 is then complete
- Plan milestone 2

## Open questions

- Cloud sessions cannot build ITK, VTK or Qt: the network policy blocks `sqlite.org` and `ftp.gnu.org`, which vcpkg downloads from. GitHub Actions builds them instead.
- Caching for cloud sessions needs a decision. The compiled libraries take about 0.4 GB on Linux and 1.3 GB on Windows. Proposal: publish the Linux ones as a GitHub release, which cloud sessions can download. Until then, use GitHub Actions.
- VTK 9.3.0 cannot write VTKHDF files. Choose how to write flow results before saved cases are built.
- VMTK sometimes finds no centreline when a vessel has perfectly flat, round ends. Milestone 3 must detect this and test a fix (decision 0016).
- Accuracy targets other than wall stress in a straight tube are proposals and need the owner's approval.
- The licences of both datasets must be confirmed before download.
- Solver speed must be measured on the laptop.
