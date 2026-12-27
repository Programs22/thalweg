# 0002. Qt 6 and VTK for the interface and 3D

**Status:** approved, 27 December 2026. The VTK version is replaced by [0013](0013-vtk-9-3-from-vcpkg.md)

**Decision:** Qt 6 Widgets with VTK 9.6.

**Why:** The most established route for embedding medical 3D views in a desktop app.

**Alternative considered:** Dear ImGui with custom Vulkan: more control, much more work.

**Consequences:** Qt is linked dynamically to meet the LGPL.
