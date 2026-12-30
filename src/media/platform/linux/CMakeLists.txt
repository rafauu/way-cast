add_library(waycast_media_platform)

# -----------------------------------------------------------------------------
# Sources
# -----------------------------------------------------------------------------

target_sources(waycast_media_platform
  PUBLIC
    FILE_SET CXX_MODULES TYPE CXX_MODULES FILES
      Xdp.cppm
  PRIVATE
    Xdp.cpp
)

# -----------------------------------------------------------------------------
# Linking
# -----------------------------------------------------------------------------

target_link_libraries(waycast_media_platform
  PRIVATE
    PkgConfig::GSTREAMER
    PkgConfig::LIBPORTAL
    waycast_logger
    waycast_media_core
)
