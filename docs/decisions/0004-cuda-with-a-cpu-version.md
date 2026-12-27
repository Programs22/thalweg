# 0004. CUDA with a CPU version

**Status:** approved, 27 December 2026

**Decision:** One solver interface with a CPU version and a CUDA version.

**Why:** The laptop has an RTX 3050. The CPU version is the reference and runs in cloud tests.

**Alternative considered:** Vulkan compute: works on any GPU, but harder to develop and debug.

**Consequences:** Both versions must pass the same tests. The project must build without CUDA installed.
