# 0009. VMTK for centrelines, replaceable later

**Status:** approved, 27 December 2026

**Decision:** VMTK behind our own interface. A surface and its endpoints go in; centreline points, radii and branches come out.

**Why:** Established vascular code. A trial with VMTK 1.5.2 and VTK 9.6.2 on Linux recovered a curved test tube accurately, away from its ends.

**Alternative considered:** Our own version: fewer dependencies but more risk.

**Consequences:** Build without TetGen, which restricts commercial distribution. No VMTK types leave the geometry module. Each saved case records the method and version. Any replacement passes the same tests. We write our own aneurysm neck detection.
