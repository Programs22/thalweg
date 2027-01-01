# 0016. Build only VMTK's centreline code

**Status:** approved, 1 January 2027

**Decision:**

- Thalweg builds VMTK 1.5.2 from its own vcpkg recipe, in `vcpkg-ports/vmtk-centrelines`. It compiles only the 14 source files that find centrelines.
- The recipe deletes TetGen before anything is compiled, and stops if TetGen is not where it expects.
- VMTK is an optional feature, `THALWEG_WITH_VMTK`, off by default. The full presets turn it on.
- In milestone 1, VMTK is used only in a test. The geometry interface from decision 0009 comes in milestone 3.
- The test uses a generated tube of 2 mm radius, bent through a quarter turn with a 20 mm bend radius. Over the middle 80% of its length, the centreline must be within 0.1 mm and the radius within 5%.

**Why:** vcpkg has no VMTK recipe. VMTK's own build turns TetGen on by default, needs ITK, and compiles far more than Thalweg uses. TetGen limits commercial use, which GPL v3 does not allow. The centreline files need only VTK.

**Alternatives considered:** Build all of VMTK with TetGen turned off, which is slower and leaves restricted code in the source folder. Copy the files into this repository, which makes updates harder to follow.

**Result:** VMTK 1.5.2 works with VTK 9.3.0. On five generated tubes, the largest centreline error was 0.003 mm and the largest radius error was 0.007 mm, or 0.4%.

**Consequences:**

- VMTK can fail to find a centreline. It then reports a warning or an error, and returns a line that is empty or too short. Milestone 3 must check for this and tell the user.
- It failed on a perfectly regular tube. It also failed on 8 of 60 tubes with perfectly flat, round ends, because VTK's Delaunay step left out the centre of one end. With points moved by up to 10% of their spacing, ends included, all 60 worked. The test therefore uses slightly irregular tubes.
- Vessel models are usually cut with flat ends, so milestone 3 must test that case.
- Branches are not tested yet.
- A VMTK update means checking the list of files and the place of TetGen again.
