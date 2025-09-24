cmake_minimum_required(VERSION 3.20)
project(GPSystem LANGUAGES CXX)

# C++23
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile commands for VS Code IntelliSense
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

message(STATUS "CMake version: ${CMAKE_VERSION}")
message(STATUS "Project source dir: ${PROJECT_SOURCE_DIR}")

# Optional: Ninja
if(NOT CMAKE_GENERATOR)
    find_program(NINJA_EXECUTABLE ninja)
    if(NINJA_EXECUTABLE)
        set(CMAKE_GENERATOR "Ninja" CACHE STRING "" FORCE)
        message(STATUS "Using Ninja generator: ${NINJA_EXECUTABLE}")
    else()
        message(STATUS "Ninja not found; using default generator")
    endif()
endif()

# Add src directory
message(STATUS "Adding src/ subdirectory")
add_subdirectory(src)
