# 0014. Optional libraries and caching

**Status:** approved, 27 December 2026

**Decision:**

- ITK, VTK and Qt are optional vcpkg features, off by default. The core library builds without them.
- GitHub Actions keeps the compiled libraries in GitHub's own cache.
- GitHub Actions builds these libraries in release mode only. The laptop builds debug and release.
- The full build runs only when library versions or related build files change, or when started by hand.
- Caching for cloud sessions is chosen later, once build time and size are measured.

**Why:** These libraries are slow to compile, and most changes do not affect them. GitHub's cache is free up to 10 GB.

**Alternatives considered:** GitHub Packages, which has only 500 MB free for private repositories. A full build on every pull request, which is slow.

**Consequences:** GitHub deletes cache entries that are unused for 7 days, and `main` cannot use a cache made in a pull request. A full rebuild is therefore needed from time to time. Debug builds against these libraries are tested only on the laptop.
