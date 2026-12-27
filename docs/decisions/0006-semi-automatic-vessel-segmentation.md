# 0006. Semi-automatic vessel segmentation

**Status:** approved, 27 December 2026

**Decision:** Semi-automatic segmentation with manual correction. AI segmentation comes later as an add-on.

**Why:** Predictable, and needs no training or large GPU.

**Alternative considered:** AI segmentation from the start.

**Consequences:** Segmentation sits behind an interface, so an AI method can be added without changing other modules.
