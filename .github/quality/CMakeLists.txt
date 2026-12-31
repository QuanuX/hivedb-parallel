# Copyright (c) 2026 QuanuX
# SPDX-License-Identifier: AGPL-3.0-only
cmake_minimum_required(VERSION 3.31)
project(HiveDBInstalledConsumer LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
find_package(HiveDBPluginApi 0.2.0 EXACT CONFIG REQUIRED)
find_package(HiveDBParallel 0.2.0 EXACT CONFIG REQUIRED)
add_executable(consume consumer.cpp)
# The install under test chooses the module once, at configure/generate time.
target_compile_definitions(consume PRIVATE
    HIVEDB_INSTALLED_MODULE="$<TARGET_FILE:HiveDB::parallel>")
target_link_libraries(consume PRIVATE HiveDB::plugin_api ${CMAKE_DL_LIBS})
enable_testing()
add_test(NAME installed_consumer COMMAND consume)
add_test(NAME reject_module_override COMMAND consume "$<TARGET_FILE:HiveDB::parallel>")
set_tests_properties(reject_module_override PROPERTIES WILL_FAIL TRUE)
