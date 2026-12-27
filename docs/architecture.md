# Thalweg: architecture v0.1

Version 0.1, 27 December 2026. Changes to an approved choice need a new record in [decisions](decisions/README.md).

## Summary and approved decisions

Thalweg is a desktop app that turns a brain scan into a 3D aneurysm model, simulates its blood flow, and shows how uncertain each result is. It is a research tool: it never labels an aneurysm safe or dangerous.

Four choices are settled: a standalone C++20 app with a separate core library, Qt 6 with VTK, our own lattice Boltzmann flow solver, and CUDA with a CPU version. Decisions A to E below were approved on 27 December 2026.

| Decision | Choice | Why | Alternative |
| --- | --- | --- | --- |
| A. First test data | OpenNeuro ds005096 (MRA) | Includes scans, expert outlines and 3D models | Later: the 99-patient CTA set, as a second validation dataset |
| B. Finding the vessels | Semi-automatic, with user correction | Predictable, and needs no training or large GPU | Later: AI segmentation, as an add-on |
| C. Project licence | GPL v3 | Anyone can reuse it, but versions they distribute must stay open. Also covers patents | Apache 2.0, which also allows closed products |
| D. First flow model | Rigid walls, constant viscosity, steady flow | Can be checked against exact answers | Later: pulsing flow, in the last milestone |
| E. Centreline extraction | Use the VMTK library behind our own interface | Established vascular code, replaceable later | Later, if needed: our own version, held to the same tests |

**Conditions on C and E**

- **Licence:** GPL v3 needs a linking exception for CUDA, which is closed-source.
- **VMTK:** it is built without TetGen, whose terms restrict commercial distribution. Its Windows C++ build is tested in the first milestone.
- **Replaceable:** no VMTK types leave the geometry module, and each saved case records the centreline method and version.

## Scope of version 1

Version 1 takes one scan of one aneurysm from import to a flow result with error ranges.

**Included**

- Import DICOM and NIfTI scans, and remove patient identifiers on import
- Outline the vessels semi-automatically, with manual correction
- Measure aneurysm size, neck width, volume and shape
- Simulate steady flow, then pulsing flow in the last milestone
- Show slices, 3D surfaces, streamlines and wall stress
- Show the uncertainty of every flow result
- Save each case so that another person can repeat it exactly

**Left out**

- Rupture prediction, diagnosis or treatment advice
- Moving vessel walls, blood clotting, stents and coils
- PACS connection and multi-user features

## System structure

The core library never depends on Qt, so everything scientific can be tested without a screen.

```mermaid
flowchart TB
    app["Desktop app<br/>Qt 6 and VTK"] --> core
    cli["Command line<br/>batch runs, tests, cloud"] --> core
    subgraph core["Core library, C++20, no Qt"]
        direction LR
        import["Import<br/>ITK"] --> segment["Segment<br/>ITK"] --> geometry["Geometry<br/>VTK, VMTK"] --> flow["Flow"] --> uq["Uncertainty"]
    end
    flow --> cpu["CPU solver<br/>reference"]
    flow --> cuda["CUDA solver<br/>fast runs"]
    core <--> saved["Saved case<br/>settings, masks, results, versions"]
    saved --> checks["Independent checks<br/>Python, OpenFOAM"]
```

Three rules keep the parts independent:

- **One solver interface, two versions.** The CPU and CUDA solvers must pass the same tests and agree within a set tolerance.
- **Modules pass plain data.** ITK and VTK types stay inside the modules that use them, so either library can be replaced.
- **Long work runs in the background.** The interface stays responsive, and every run can be cancelled.

## Technology stack

Every library is pinned to a fixed version, so a result can be reproduced later.

| Part | Choice | Reason |
| --- | --- | --- |
| Compiler (Windows) | Visual Studio 2022 | [CUDA 13.4 supports it with C++20](https://docs.nvidia.com/cuda/archive/13.4.2/cuda-installation-guide-microsoft-windows/index.html). VS 2026 is listed too, but a [user has reported a compiler rejection](https://forums.developer.nvidia.com/t/cuda-13-4-1-nvcc-13-4-59-rejects-complete-visual-studio-build-tools-2026-with-host-compiler-targets-unsupported-os/383253) |
| Compiler (Linux) | GCC, core library only | Used by cloud sessions and automated tests |
| Imaging | ITK 5.4 | The [long-term support line](https://docs.itk.org/en/latest/releases/6.0b02.html); ITK 6 is a later upgrade |
| 3D and meshes | VTK 9.3.0 | The newest version in vcpkg ([decision 0013](decisions/0013-vtk-9-3-from-vcpkg.md)) |
| Interface | Qt 6 Widgets | Most established route for embedding VTK. Linked dynamically to meet the LGPL licence |
| GPU | CUDA 13.4 | Matches the RTX 3050 |
| Build and packages | CMake presets, vcpkg | Same build on the laptop and in the cloud |
| Tests | GoogleTest, plus Python for validation plots | Separates code checks from scientific checks |
| Saved cases | JSON settings, NIfTI masks, VTKHDF flow results | Open formats that other tools can read. VTK 9.3.0 reads VTKHDF but cannot write it, so the writing method is still open |

The laptop runs Windows build 26300, which is newer than the 25H2 release in NVIDIA’s list. CUDA therefore gets a small test program before any solver work depends on it.

## Flow solver

The solver stores only the cells inside the vessel, which lets a 0.1 mm grid fit easily on the laptop GPU.

**Existing alternative:** [HemeLB](https://github.com/hemelb-codes/hemelb) is an open-source lattice Boltzmann solver for blood vessels, under the LGPL. Thalweg keeps its own solver, as confirmed on 27 December 2026, to run on a Windows laptop and repeat quickly for the uncertainty analysis. HemeLB is a possible second comparison beside OpenFOAM.

| Grid spacing | Cells in a 30 mm cube | Cells inside vessels | GPU memory, full grid | GPU memory, vessel cells only |
| --- | --- | --- | --- | --- |
| 0.1 mm | 27 million | 2.7 million | 4.6 GB | 0.5 GB |
| 0.075 mm | 64 million | 6.4 million | 11.0 GB | 1.1 GB |
| 0.05 mm | 216 million | 21.6 million | 37.2 GB | 3.6 GB |

These are design estimates. They assume vessels fill 10% of the cube, and 172 bytes per cell for a full grid or 168 for vessel cells only. The laptop GPU is assumed to have 4 GB, so 0.05 mm is probably out of reach.

**Approved grid:** 0.1 mm for development and uncertainty runs, and 0.075 mm to confirm final results. The finer grid is expected to take about three times longer per run.

**Method**

- **Model:** D3Q19, meaning 19 flow directions per 3D cell, in 32-bit precision.
- **Collision step:** multiple relaxation times. The simplest method (BGK) risks instability here, because the relaxation time is about 0.51, close to the 0.5 limit.
- **Vessel wall:** linearly interpolated bounce-back. In a [cerebral aneurysm study](https://doaj.org/article/04346d20a8a947918e38d14a3f702216), it was more stable than the quadratic version. The simpler half-way version gave lower wall stress.
- **Inflow and outflow:** a set flow rate at the inlet, and flow split between outlets by vessel size.
- **Blood:** density 1060 kg/m³ and viscosity 3.5 mPa·s, both adjustable.

**Run time:** one simulated heartbeat at 0.1 mm needs about 100,000 steps, assuming a 1 m/s peak speed. That is roughly 15 minutes if the GPU updates 300 million cells per second, a figure we must measure. This is why steady flow comes first.

## Uncertainty analysis

Each case is simulated many times with plausible changes to its inputs, and the spread of the results is shown beside the main value.

| Input varied | How | Why it matters |
| --- | --- | --- |
| Vessel outline | Move the wall in and out by a fraction of a voxel | A 2 mm artery spans only about 5 voxels in a 0.4 mm scan |
| Inflow rate | Sample a published range | A patient’s true flow is rarely measured |
| Surface smoothing | Light, medium, strong | Smoothing can remove real features |
| Viscosity | Sample a normal range | It varies between people |

The first version uses about 20 steady runs per case. It reports the middle value, the range, and which input caused most of the spread. The 3D view marks wall areas where the runs disagree.

The range covers only the inputs we vary. The app must say so, because errors in the model itself are not included.

## Validation plan

The solver must pass each check before it moves to the next, harder one. The wall stress targets in check 1 are approved; the others are still proposals.

| Check | Compared with | Proposed target |
| --- | --- | --- |
| 1. Steady flow in a straight tube | Exact solution (Poiseuille) | Velocity within 1%. Wall stress within 5% on average and 10% at any point (approved) |
| 2. Pulsing flow in a tube | Exact solution (Womersley) | Velocity within 2% |
| 3. Grid refinement | Its own results on finer grids | Error shrinks at the expected rate |
| 4. CPU against CUDA | Each other | Velocity within 0.1% |
| 5. Real aneurysm, steady flow | OpenFOAM on the same shape | Average wall stress within 10% |
| 6. Measurements | Expert outlines and models in the dataset | Volume within 10% |

**First dataset:** [OpenNeuro ds005096](https://pmc.ncbi.nlm.nih.gov/articles/PMC11139857) has 63 patients and 85 aneurysms. It includes NIfTI scans, expert masks and STL models, and 24 patients have follow-up scans. Its article is CC BY 4.0, but the dataset’s own licence must be confirmed before download.

The [99-patient CTA dataset](https://doaj.org/article/8999e3f9bd764f759cef5d81acd08933) comes second because it includes flow results. Its licence and simulation settings still need checking. No patient data goes into the code repository.

## Development workflow

Cloud sessions build and test the core library, while the laptop handles CUDA and the interface.

| Work | Where | Reason |
| --- | --- | --- |
| Core library, CPU solver, unit tests | Cloud | Needs no GPU, and the laptop can be off |
| CUDA solver, 3D interface, speed tests | Laptop | Needs the RTX 3050 and a screen |
| Automated checks on every change | GitHub | Catches errors before review |

- **Decisions:** each important choice gets a one-page record in the repository, approved by you before it is built.
- **Changes:** Claude works on a branch and opens a pull request. You approve what is merged.
- **Interruptions:** Claude commits and pushes after each step and updates `PROGRESS.md`, because [unpushed work can be lost](https://code.claude.com/docs/en/claude-code-on-the-web#environment-expired) if a cloud machine is removed.
- **Build time:** ITK and VTK are slow to compile. Cloud sessions use prebuilt packages, since a [setup script is cached only if it finishes in about five minutes](https://code.claude.com/docs/en/cloud-environments).

## Milestones

Each milestone ends with something you can run and judge.

1. **Foundation:** the empty app and core library build on Windows and Linux, tests run automatically, and the CUDA test program works.
2. **See:** open one public scan and view it as slices and in 3D.
3. **Measure:** outline the vessel, correct it, and report aneurysm size within the validation target.
4. **Simulate on CPU:** pass the straight-tube and grid checks.
5. **Simulate on GPU:** match the CPU solver and measure the real speed.
6. **Real aneurysm:** show steady flow and wall stress, compared with OpenFOAM.
7. **Uncertainty:** run the set of variations and show the ranges in 3D.
8. **Release 1.0:** add pulsing flow, documentation and an example case.

## Main risks

| Risk | Response |
| --- | --- |
| Scans are too coarse for reliable wall stress | Report the uncertainty, and refuse to run when a vessel has too few voxels |
| A convincing picture hides a wrong result | Show validation status and ranges next to every flow result |
| 4 GB of GPU memory is too little | Store vessel cells only, simulate a smaller region, or use a coarser grid |
| Someone uses it for patient care | Show “Research use only” in the app and on every export |
| An employer claims rights to the work | Check your contract before the first commit, and use no work code or data |
| Pro usage limits slow progress | Keep tasks small, and push after every step |
