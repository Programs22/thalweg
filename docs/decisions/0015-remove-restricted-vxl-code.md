# 0015. Remove restricted code from VXL

**Status:** approved, 28 December 2026

**Decision:** Thalweg builds VXL, a maths library that ITK uses, from its own copy of the vcpkg recipe. The copy is in `vcpkg-ports/vxl`. It removes the Triangle and `rpoly` routines before anything is compiled.

**Why:** Triangle's licence allows use in a commercial system only by arrangement with the author. `rpoly` is under ACM copyright. GPL v3 does not allow such limits. ITK's own copy of VXL leaves out both routines, but vcpkg does not use that copy.

**Alternatives considered:** Keep the code and check each release, which could miss a routine that a later ITK feature brings in. Make vcpkg's ITK use its own copy of VXL, which means maintaining a larger recipe.

**Consequences:** `vnl_rpoly_roots`, a VXL class that finds polynomial roots, is not available. The recipe must be compared with vcpkg's version whenever vcpkg is updated. The build stops if VXL moves one of the removed files.
