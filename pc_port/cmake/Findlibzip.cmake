# Findlibzip shim for the FetchContent build: libzip's in-tree build
# provides the libzip::zip ALIAS target, but its *-targets.cmake is only
# written by export() at generate time, so a same-configure
# find_package(libzip) against the binary dir fails.
if(TARGET libzip::zip)
  set(libzip_FOUND TRUE)
endif()
