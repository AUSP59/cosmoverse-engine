# SPDX-License-Identifier: Apache-2.0
cmake_minimum_required(VERSION 3.20)
project(cosmoverse_engine VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(COSMO_BUILD_TESTS "Build tests" ON)

# Generate version header
configure_file(${PROJECT_SOURCE_DIR}/include/cosmoverse/version.hpp.in ${PROJECT_BINARY_DIR}/generated/version.hpp @ONLY)

# Library
add_library(cosmoverse STATIC
  src/c_api.cpp
  src/core/log.cpp
  src/core/config.cpp
  src/core/hash.cpp
  src/core/thread_pool.cpp
  src/core/log_env.cpp
  src/core/config_env.cpp
)

target_include_directories(cosmoverse PUBLIC
  ${PROJECT_SOURCE_DIR}/include
  ${PROJECT_BINARY_DIR}/generated
)

target_compile_definitions(cosmoverse PUBLIC COSMO_VERSION="\"${PROJECT_VERSION}\"")

# CLI
add_executable(cosmoverse_cli apps/cosmoverse.cpp)
set_target_properties(cosmoverse_cli PROPERTIES OUTPUT_NAME cosmoverse)
target_link_libraries(cosmoverse_cli PRIVATE cosmoverse)

# Tests
if (COSMO_BUILD_TESTS)
  enable_testing()

  add_executable(cosmo_test_main tests/test_main.cpp)
  target_link_libraries(cosmo_test_main PRIVATE cosmoverse)
  add_test(NAME cosmo_test_main COMMAND cosmo_test_main)

  add_executable(cosmo_test_c_api tests/test_c_api.c)
  target_link_libraries(cosmo_test_c_api PRIVATE cosmoverse)
  add_test(NAME cosmo_test_c_api COMMAND cosmo_test_c_api)

  add_executable(cosmo_test_smoke tests/smoke.cpp)
  target_link_libraries(cosmo_test_smoke PRIVATE cosmoverse)
  add_test(NAME cosmo_test_smoke COMMAND cosmo_test_smoke)

  add_executable(cosmo_test_config_env tests/test_config_env.cpp)
  target_link_libraries(cosmo_test_config_env PRIVATE cosmoverse)
  add_test(NAME cosmo_test_config_env COMMAND cosmo_test_config_env)
endif()
