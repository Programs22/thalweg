# 0013. VTK 9.3.0 from vcpkg

**Status:** approved, 27 December 2026. Replaces the VTK version in [0002](0002-qt-6-and-vtk-for-the-interface-and-3d.md); the rest of 0002 still applies.

**Decision:** Use VTK 9.3.0, the newest version that vcpkg provides, instead of VTK 9.6.

**Why:** vcpkg supplies ITK, VTK and Qt from one pinned release, so we do not maintain our own VTK package.

**Alternatives considered:** Our own vcpkg package for VTK 9.6, or building VTK separately. Both add work with every update.

**Consequences:**

- VTK 9.3.0 can read VTKHDF files but has no `vtkHDFWriter`, which first appears in VTK 9.4. How to write flow results must be decided before saved cases are built.
- The VMTK trial in [0009](0009-vmtk-for-centrelines-replaceable-later.md) used VTK 9.6.2. It must be repeated with VTK 9.3.0.
- VTK 9.3.0 has not yet been built with the ITK and Qt versions in the same vcpkg release. Milestone 1, part B checks this.
