cmake_minimum_required(VERSION 3.28)
project(GPSystem)

# Print status
message(STATUS "Configuring src/ directory")

# --- Header-only library target ---
add_library(GPSystemCore INTERFACE)
message(STATUS "Created INTERFACE library GPSystemCore (header-only)")

# Include directories
set(Empirical_INCLUDE "${CMAKE_SOURCE_DIR}/third-party/Empirical/include")
target_include_directories(GPSystemCore INTERFACE
    "${CMAKE_SOURCE_DIR}/include"
    ${Empirical_INCLUDE}
)

message(STATUS "Include directories for GPSystemCore:")
message(STATUS "  ${CMAKE_SOURCE_DIR}/include")
message(STATUS "  ${Empirical_INCLUDE}")

# --- Build type configuration ---
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Release" CACHE STRING
        "Choose the build type (Debug or Release)" FORCE)
endif()

message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

# Default options
option(BUILD_NATIVE "Build native terminal version" ON)
option(BUILD_WEB "Build web version" OFF)

# Put runtime outputs in the current CMake binary dir (so build/debug/NativeSystem)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# simple global compile flags (applies to all targets)
set(COMMON_FLAGS -Wall -Wextra -Wpedantic)
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options(-O0 -g ${COMMON_FLAGS})
else()
    add_compile_options(-O3 -DNDEBUG ${COMMON_FLAGS})
endif()


# --- Executable targets ---

if(BUILD_NATIVE)
    add_executable(NativeSystem terminal_main.cpp)
    target_link_libraries(NativeSystem PRIVATE GPSystemCore)
    target_compile_options(NativeSystem PRIVATE ${CMAKE_CXX_FLAGS})
endif()

if(BUILD_WEB)
    add_executable(WebSystem web_main.cpp)
    target_link_libraries(WebSystem PRIVATE GPSystemCore)
    target_compile_options(WebSystem PRIVATE ${CMAKE_CXX_FLAGS})
endif()
