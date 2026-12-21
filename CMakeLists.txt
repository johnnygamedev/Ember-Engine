cmake_minimum_required(VERSION 3.25)
project(Ember VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(EMBER_BUILD_TESTS   "Build unit tests"                ON)
option(EMBER_BUILD_SANDBOX "Build the sandbox demo app"      ON)
option(EMBER_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" ON)
option(EMBER_SANITIZE      "Enable AddressSanitizer + UBSan" OFF)

list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)
include(CompilerWarnings)
include(Sanitizers)
include(Dependencies)

add_subdirectory(engine)

if(EMBER_BUILD_SANDBOX)
  add_subdirectory(apps/sandbox)
endif()

if(EMBER_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
