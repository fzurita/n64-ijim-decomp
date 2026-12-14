# FindSDL2 shim for the FetchContent build (see Findtinyxml2.cmake):
# SDL2 built in-tree provides SDL2-static/SDL2 targets but its
# SDL2Config.cmake references a generate-phase targets file, so RT64's
# find_package(SDL2 REQUIRED) cannot consume the binary dir directly.
# Vendored RT64 is an SDL2-API codebase (imgui_impl_sdl2_custom,
# rt64_application_window); system SDL3 headers are API-incompatible.
if(TARGET SDL2-static)
  set(SDL2_FOUND TRUE)
  set(SDL2_INCLUDE_DIRS "${SDL2_SOURCE_DIR}/include;${SDL2_BINARY_DIR}/include")
  set(SDL2_LIBRARIES SDL2-static)
endif()
