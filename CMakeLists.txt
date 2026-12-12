cmake_minimum_required(VERSION 3.20)
project(csys-engine VERSION 0.0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(extern)

add_subdirectory(proj/engine)
add_subdirectory(proj/sandbox)
add_subdirectory(proj/runtime)
add_subdirectory(proj/editor)