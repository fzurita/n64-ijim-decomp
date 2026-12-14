# [winBringupWIN573] Cross-build toolchain file: Debian mingw-w64 posix-thread
# variants ON A LINUX HOST (Linux-native compiler binaries consuming POSIX
# paths natively; output PE32+ exes run on the WSL2 *Windows host* via
# binfmt_misc interop from a Windows-native cwd such as Y:\).
#
# Compiler provenance (G0): owner apt-installed packages `gcc-mingw-w64-x86-64`
# + `g++-mingw-w64-x86-64` (Debian 14-win32 / 14-posix split). We deliberately
# pick the -posix suffixed drivers because guest-side semantics assume
# POSIX-flavoured runtime behaviour even though our own tree currently issues
# ZERO direct pthread_* calls (verified by census).
#
# This file is ADDITIVE: nothing references it unless -DCMAKE_TOOLCHAIN_FILE
# names it, so Linux configures are untouched byte-for-byte.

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

# Static libstdc++/libgcc/libwinpthread keeps legs to one .exe per target
# (no DLL hunting in the host cwd at boot time).
set(CMAKE_EXE_LINKER_FLAGS_INIT "-static -static-libgcc -static-libstdc++")

# [winRecipeORCH574] RECIPE COMPLETION FIX — reproducibility defect found by an
# independent orchestrator cross-build of merged master 96d2a89af: configuring
# with ONLY `-DCMAKE_TOOLCHAIN_FILE=cmake/toolchain-mingw-posix.cmake` failed at
# src/l2_substrate/mem.c:57 (`implicit declaration of aligned_alloc`, and that
# project flag is -Werror=implicit-function-declaration => hard stop), because
# winport/winport.h declares the mingw-side shims but NOTHING in the committed
# tree actually injects it. The lane had supplied `-include <abs>/winport/winport.h
# -isystem <abs>/winport/include` on the cmake command line (verified in their own
# build-win573/CMakeCache.txt C_C_FLAGS) where <abs> pointed at THEIR worktree, so
# the delivered Windows .exe could not be rebuilt from what is committed.
#
# Fix lives HERE rather than in any CMakeLists: this file is read ONLY when it is
# named explicitly via -DCMAKE_TOOLCHAIN_FILE, therefore Linux configures cannot
# observe this change even in principle — zero risk to byte-exact Linux builds.
# Paths are derived from this file's OWN location, never a hardcoded worktree.
get_filename_component(IJIM_WINPORT_ROOT "${CMAKE_CURRENT_LIST_DIR}/../winport" ABSOLUTE)
if(NOT EXISTS "${IJIM_WINPORT_ROOT}/winport.h")
  message(FATAL_ERROR
    "[toolchain-mingw-posix] winport layer not found relative to this toolchain "
    "file (looked for ${IJIM_WINPORT_ROOT}/winport.h). Cross-build aborted rather "
    "than silently producing a binary missing its compat shims.")
endif()
foreach(_ijim_lang IN ITEMS C CXX)
  string(TOUPPER "CMAKE_${_ijim_lang}_FLAGS_INIT" _ijim_var)
  set(${_ijim_var}
      "-include ${IJIM_WINPORT_ROOT}/winport.h -isystem ${IJIM_WINPORT_ROOT}/include"
      CACHE STRING "" FORCE)
endforeach()
message(STATUS "[toolchain-mingw-posix] force-including ${IJIM_WINPORT_ROOT}/winport.h "
               "(self-locating recipe; no manual -DCMAKE_C_FLAGS needed)")

# RDP-backend builds additionally need the generated MinGW Vulkan import lib and
# Khronos headers. We deliberately do NOT cache those paths here: they are
# machine-local (the header tree lives outside this repo), and silently pinning a
# stale absolute path is exactly the defect this block was added to repair. The
# in-tree artifact ships with provenance; pass it explicitly when enabling the
# backend, e.g.
#   -DIJIM_ENABLE_RDP_BACKEND=ON \
#   -DVulkan_INCLUDE_DIR=$HOME/opt/vulkansdk/x86_64/include \
#   -DVulkan_LIBRARY=$PWD/scripts/winport_lane/vulkan_import/libvulkan-1.a
if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/../scripts/winport_lane/vulkan_import/libvulkan-1.a")
  message(STATUS "[toolchain-mingw-posix] for -DIJIM_ENABLE_RDP_BACKEND=ON also pass "
                 "-DVulkan_INCLUDE_DIR=<Khronos headers> and "
                 "-DVulkan_LIBRARY=${CMAKE_CURRENT_LIST_DIR}/../scripts/winport_lane/vulkan_import/libvulkan-1.a")
endif()
