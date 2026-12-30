if(CMAKE_HOST_SYSTEM_NAME STREQUAL "Linux")
  set(DETECTED_TRIPLET "x64-linux-dynamic-release")
elseif(CMAKE_HOST_SYSTEM_NAME STREQUAL "Windows")
  set(DETECTED_TRIPLET "x64-mingw-dynamic-release")
else()
  message(FATAL_ERROR
    "Unsupported host OS: ${CMAKE_HOST_SYSTEM_NAME}")
endif()

set(VCPKG_HOST_TRIPLET "${DETECTED_TRIPLET}"
  CACHE STRING "vcpkg host triplet" FORCE)
set(VCPKG_TARGET_TRIPLET "${DETECTED_TRIPLET}"
  CACHE STRING "vcpkg target triplet" FORCE)

include("${CMAKE_CURRENT_LIST_DIR}/../../vcpkg/scripts/buildsystems/vcpkg.cmake")
