if(DEFINED ENV{VCPKG_ROOT} AND EXISTS "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake")
  set(_viz_vcpkg_toolchain "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake")
elseif(EXISTS "${CMAKE_CURRENT_LIST_DIR}/../vcpkg/scripts/buildsystems/vcpkg.cmake")
  set(_viz_vcpkg_toolchain "${CMAKE_CURRENT_LIST_DIR}/../vcpkg/scripts/buildsystems/vcpkg.cmake")
else()
  message(FATAL_ERROR
    "Could not locate vcpkg toolchain. Set VCPKG_ROOT to your vcpkg directory or clone vcpkg to ${CMAKE_CURRENT_LIST_DIR}/../vcpkg")
endif()

include("${_viz_vcpkg_toolchain}")
