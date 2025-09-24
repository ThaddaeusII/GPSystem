cmake_minimum_required(VERSION 3.20)
project(GPSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Options to toggle build modes
option(BUILD_TESTS "Build tests" ON)
option(BUILD_NATIVE "Build native target" ON)
option(BUILD_WEB "Build WebAssembly target" OFF)

# Add include directory for headers
include_directories(${PROJECT_SOURCE_DIR}/include)

# Add subdirectories
add_subdirectory(src)

if (BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
