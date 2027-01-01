# Builds only the VMTK files that find centrelines. See docs/decisions/0016.
vcpkg_check_linkage(ONLY_STATIC_LIBRARY)

vcpkg_from_github(
    OUT_SOURCE_PATH SOURCE_PATH
    REPO vmtk/vmtk
    REF v${VERSION}
    SHA512 f022c13917aac5e01364d873f40e27cda16aa50d873a7a00085962ff3a0924209529b99c5a0c18db81d7b2932fbe2014e109947daef735244af4cfdd6c5587d6
    HEAD_REF master
)

# TetGen limits commercial use, so it is deleted before anything is compiled.
set(tetgen "${SOURCE_PATH}/vtkVmtk/Utilities/tetgen1.4.3")
if(NOT EXISTS "${tetgen}")
    message(FATAL_ERROR "Cannot find TetGen in VMTK. Check where it moved, and remove it there.")
endif()

file(REMOVE_RECURSE "${tetgen}")

# VMTK's own build needs ITK and compiles everything, so a small one replaces it.
file(COPY "${CURRENT_PORT_DIR}/CMakeLists.txt" "${CURRENT_PORT_DIR}/vmtk-centrelines-config.cmake"
    DESTINATION "${SOURCE_PATH}/centrelines")

vcpkg_cmake_configure(SOURCE_PATH "${SOURCE_PATH}/centrelines" OPTIONS -DVMTK_VERSION=${VERSION})
vcpkg_cmake_install()
vcpkg_cmake_config_fixup()
vcpkg_copy_pdbs()

file(REMOVE_RECURSE "${CURRENT_PACKAGES_DIR}/debug/include" "${CURRENT_PACKAGES_DIR}/debug/share")
vcpkg_install_copyright(FILE_LIST "${SOURCE_PATH}/LICENSE")
