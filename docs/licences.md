# Library licences

Thalweg is GPL v3, so every library must be compatible with it. This is a technical check, not legal advice.

**Checked on 28 December 2026** for the pinned vcpkg version, with ITK, VTK and Qt turned on. Windows and Linux use the same packages. Licences come from vcpkg's own records. Where vcpkg has none, the library's licence file was read.

## Result

All libraries checked are compatible, after two routines are removed from VXL, a maths library that ITK uses, and TetGen is removed from VMTK.

## Removed from VXL

vcpkg builds ITK with a separate copy of VXL 3.5.0. Thalweg removes two routines from it before compiling ([decision 0015](decisions/0015-remove-restricted-vxl-code.md)):

| Routine | Concern |
|---|---|
| Triangle, `v3p/netlib/triangle.c` | Its licence allows use in a commercial system only by arrangement with the author. GPL v3 does not allow that limit. |
| `rpoly`, `v3p/netlib/toms/rpoly.c` | It is under ACM copyright. ITK's own copy of VXL removes it for that reason. |

## Removed from VMTK

**Checked on 1 January 2027** for VMTK 1.5.2. Thalweg deletes TetGen from the VMTK source before compiling, because its licence limits commercial use. It then compiles only the files that find centrelines ([decision 0016](decisions/0016-vmtk-centrelines-only.md)). Each of those files is under VMTK's BSD licence, and parts are under VTK's.

The full build on GitHub fails if TetGen or either VXL routine is found in a compiled library or program.

## Libraries

| Library | Licence |
|---|---|
| ITK, OpenSSL, egl-registry | Apache 2.0 |
| VTK, VMTK, GoogleTest, HDF5, PCRE2, libuuid, verdict, GDCM | BSD 3-clause style |
| Qt (all modules used) | LGPL v3 or GPL v3 |
| fmt, JsonCpp, md4c, nlohmann-json, PEGTL, pugixml, libxml2, brotli, fontconfig, exprtk, PROJ, libgeotiff | MIT |
| HarfBuzz | MIT style |
| Expat | MIT and CC0 |
| lz4, libaec, OpenJPEG, libspng | BSD 2-clause, and libpng for libspng |
| Eigen | MPL 2.0 |
| FreeType | FreeType licence or GPL v2 or later |
| fast_float, utfcpp, polyclipping | Boost, or a choice that includes it |
| double-conversion, GLEW, MINC | BSD style |
| libjpeg-turbo | BSD 3-clause and IJG |
| libtiff, libpng, bzip2, curl, zlib, liblzma | Their own permissive licences |
| libb2 | CC0 |
| SQLite, nifticlib | Public domain |
| libiconv | LGPL v2.1 or later |
| gl2ps | LGPL v2 or later, or the GL2PS licence |

`gperf` is GPL v3 and runs only during the build.

## Not checked

- VTK and ITK also contain copies of other projects' code. Those licences were not read one by one.
