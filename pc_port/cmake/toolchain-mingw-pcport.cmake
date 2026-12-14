# [ws5Pack] Bare MinGW cross toolchain for pc_port ONLY.
# The repo-root cmake/toolchain-mingw-posix.cmake force-includes
# winport/winport.h into every TU; its `#define free(q)` rewrite breaks
# vendored RT64/plume (member function named `free`). pc_port has its
# own _WIN32 seams (pcWinDeploy) and must NOT inherit winport — exactly
# as pc_interactive.cpp's setenv shim comment records. This file is
# additive: nothing references it unless named via CMAKE_TOOLCHAIN_FILE.
set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR AMD64)

find_program(IJIM_MINGW_C   NAMES x86_64-w64-mingw32-gcc-posix   REQUIRED)
find_program(IJIM_MINGW_CXX NAMES x86_64-w64-mingw32-g++-posix   REQUIRED)
find_program(IJIM_MINGW_RC  NAMES x86_64-w64-mingw32-windres     REQUIRED)

set(CMAKE_C_COMPILER   ${IJIM_MINGW_C})
set(CMAKE_CXX_COMPILER ${IJIM_MINGW_CXX})
set(CMAKE_RC_COMPILER  ${IJIM_MINGW_RC})

set(CMAKE_FIND_ROOT_PATH /usr/x86_64-w64-mingw32)
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)

set(CMAKE_EXE_LINKER_FLAGS_INIT "-static -static-libgcc -static-libstdc++")

# Header-only shims (execinfo.h backtrace stub, dlfcn.h) from the repo
# winport/include dir — include path ONLY, never the macro-laden
# winport.h force-include (see header comment).
get_filename_component(_pc_winport_inc "${CMAKE_CURRENT_LIST_DIR}/../../recomp/winport/include" ABSOLUTE)
if(EXISTS "${_pc_winport_inc}/execinfo.h")
  set(CMAKE_C_FLAGS_INIT "-isystem ${_pc_winport_inc}")
  set(CMAKE_CXX_FLAGS_INIT "-isystem ${_pc_winport_inc}")
  message(STATUS "[toolchain-mingw-pcport] winport headers (include-only): ${_pc_winport_inc}")
endif()
