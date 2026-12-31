# Copyright (c) 2026 QuanuX
# SPDX-License-Identifier: AGPL-3.0-only
cmake_minimum_required(VERSION 3.31)
project(HiveDBParallel VERSION 0.2.0 LANGUAGES C)
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
if(MSVC)
    set(CMAKE_CXX_STANDARD 20)
else()
    set(CMAKE_CXX_STANDARD 26)
endif()
set(CMAKE_CXX_STANDARD_REQUIRED YES)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

find_package(HiveDBPluginApi 0.2.0 EXACT CONFIG REQUIRED)


add_library(hivedb_parallel MODULE plugins/modules/parallel.c)
target_link_libraries(hivedb_parallel PRIVATE HiveDB::plugin_api)
set_target_properties(hivedb_parallel PROPERTIES EXPORT_NAME parallel PREFIX ""
    C_STANDARD 11 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF
    C_VISIBILITY_PRESET hidden CXX_VISIBILITY_PRESET hidden VISIBILITY_INLINES_HIDDEN YES)
install(TARGETS hivedb_parallel EXPORT HiveDBParallelTargets LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}/hivedb/plugins/v1")
add_library(HiveDB::parallel ALIAS hivedb_parallel)

set(package_dir "${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}")
install(EXPORT ${PROJECT_NAME}Targets NAMESPACE HiveDB:: DESTINATION "${package_dir}")
configure_package_config_file(Config.cmake.in
    "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake" INSTALL_DESTINATION "${package_dir}")
write_basic_package_version_file("${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
    COMPATIBILITY ExactVersion)
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
              "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake" DESTINATION "${package_dir}")
install(FILES LICENSE NOTICE DESTINATION "${CMAKE_INSTALL_DATADIR}/licenses/${PROJECT_NAME}")
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/third_party/blake3/LICENSE_A2")
    install(DIRECTORY third_party/blake3 DESTINATION "${CMAKE_INSTALL_DATADIR}/licenses/${PROJECT_NAME}"
        FILES_MATCHING PATTERN "LICENSE*")
endif()
