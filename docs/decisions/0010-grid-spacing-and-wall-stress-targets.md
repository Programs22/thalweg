# 0010. Grid spacing and wall stress targets

**Status:** approved, 27 December 2026

**Decision:** 0.1 mm for development and uncertainty runs, 0.075 mm to confirm final results. In a straight tube, wall stress must be within 5% of the exact value on average and 10% at any point.

**Why:** The finer grid takes about three times longer per run and adds no detail to the scan. The point limit stops a good average from hiding bad spots.

**Alternative considered:** 0.075 mm for everything.

**Consequences:** Grid spacing is a setting, never a constant in the code. These targets test the solver only, not accuracy for a real patient.
