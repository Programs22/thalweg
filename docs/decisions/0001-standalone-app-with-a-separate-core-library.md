# 0001. Standalone app with a separate core library

**Status:** approved, 27 December 2026

**Decision:** A standalone C++20 desktop app. All science lives in a core library that never depends on Qt.

**Why:** Full control of the design, and everything scientific can be tested without a screen.

**Alternative considered:** A 3D Slicer extension: faster start and existing users, but less control.

**Consequences:** The core library must build and pass its tests with no Qt installed.
