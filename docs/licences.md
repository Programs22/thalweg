# Library licences

Thalweg is GPL v3, so every library must be compatible with it. This is a technical check, not legal advice.

**Checked on 27 December 2026** for the pinned vcpkg version, with ITK, VTK and Qt turned on. Windows and Linux use the same packages. Licences come from vcpkg's own records. Where vcpkg has none, the library's licence file was read.

## Result

One problem needs a decision: code inside VXL, a maths library that ITK uses. All other libraries checked are compatible.

## Problem: two routines in VXL

vcpkg builds ITK with a separate copy of VXL 3.5.0. That copy contains two routines with doubtful licences:

| Routine | Concern |
|---|---|
| Triangle, `v3p/netlib/triangle.c` | Its licence allows use in a commercial system only by arrangement with the author. GPL v3 does not allow that limit. |
| `rpoly`, `v3p/netlib/toms/rpoly.c` | It comes from the ACM TOMS collection, which may limit commercial use. No licence text was found in the file, so this is not confirmed. |

ITK's own copy of VXL removes both, but vcpkg does not use that copy. TetGen is excluded from Thalweg for a similar reason.

Neither routine was found in our Linux test programs. On Windows, Triangle was not found in any program or DLL, and `rpoly` was not checked. Later ITK features could still bring them in. The owner must decide what to do before a program that uses ITK is released.

## Libraries

| Library | Licence |
|---|---|
| ITK, OpenSSL, egl-registry | Apache 2.0 |
| VTK, GoogleTest, HDF5, PCRE2, libuuid, verdict, GDCM | BSD 3-clause style |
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
- VMTK is checked in part C.
