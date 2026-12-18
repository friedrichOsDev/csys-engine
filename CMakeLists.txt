cmake_minimum_required(VERSION 3.20)
project(csys-engine VERSION 0.0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(CSYS_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" ON)
option(CSYS_ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(CompilerWarnings)
include(Sanitizers)

add_subdirectory(extern)

enable_testing()

add_subdirectory(proj/engine)
add_subdirectory(proj/sandbox)
add_subdirectory(proj/runtime)
add_subdirectory(proj/editor)
add_subdirectory(tests)