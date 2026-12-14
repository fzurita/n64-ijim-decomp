# Findtinyxml2 shim for the FetchContent build: tinyxml2's in-tree build
# already provides the tinyxml2::tinyxml2 ALIAS target, but generates no
# *-config.cmake at configure time, so LUS's find_package(tinyxml2) fails.
if(TARGET tinyxml2::tinyxml2)
  set(tinyxml2_FOUND TRUE)
endif()
