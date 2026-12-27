# 0003. Our own lattice Boltzmann flow solver

**Status:** approved, 27 December 2026

**Decision:** A D3Q19 solver with multiple relaxation times that stores vessel cells only.

**Why:** It must run on a Windows laptop and repeat quickly for the uncertainty analysis.

**Alternative considered:** OpenFOAM: well proven, but slower here and harder to integrate. HemeLB: an existing open-source lattice Boltzmann blood flow solver, reviewed before this choice was confirmed.

**Consequences:** OpenFOAM is the independent check. HemeLB is a possible second one.
