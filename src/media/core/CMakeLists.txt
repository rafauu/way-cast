add_library(waycast_media_core)

# -----------------------------------------------------------------------------
# Sources
# -----------------------------------------------------------------------------

target_sources(waycast_media_core
  PUBLIC
    FILE_SET CXX_MODULES TYPE CXX_MODULES FILES
      Raii.cppm
      RaiiFmt.cppm
)

# -----------------------------------------------------------------------------
# Linking
# -----------------------------------------------------------------------------

target_link_libraries(waycast_media_core PRIVATE PkgConfig::GSTREAMER)

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
  target_link_libraries(waycast_media_core PRIVATE PkgConfig::LIBPORTAL)
endif()
