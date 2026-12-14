# Findspdlog shim for the FetchContent build: spdlog's in-tree build
# provides the spdlog::spdlog ALIAS target; its *-config.cmake is only
# generated for install, so LUS's find_package(spdlog) finds nothing.
if(TARGET spdlog::spdlog)
  set(spdlog_FOUND TRUE)
endif()
