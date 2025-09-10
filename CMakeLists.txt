cmake_minimum_required(VERSION 3.30)
project(toy_fork_union
  VERSION 1.0.0
  LANGUAGES CXX
)

set(SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)

# add fork_union, but exclude its tests
add_subdirectory(submodules/fork_union EXCLUDE_FROM_ALL)

# Global CMake configuration
set(CMAKE_INCLUDE_CURRENT_DIR 1)
set(CMAKE_CXX_SCAN_FOR_MODULES 0)
set(CMAKE_CXX_STANDARD 20)

# Define the executable target and its name
set(EXECUTABLE_NAME toy_fork_union)
add_executable(${EXECUTABLE_NAME} ${SOURCE_DIR}/main.cpp)

# Include directories
target_include_directories(${EXECUTABLE_NAME} PRIVATE ${SOURCE_DIR})
