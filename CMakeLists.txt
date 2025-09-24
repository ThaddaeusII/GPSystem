cmake_minimum_required(VERSION 3.20)
project(GPSystem VERSION 0.1.0 LANGUAGES CXX)

# C++23
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile commands for VS Code IntelliSense
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

message(STATUS "CMake version: ${CMAKE_VERSION}")
message(STATUS "Project source dir: ${PROJECT_SOURCE_DIR}")

# Optional: Ninja
if(NINJA_EXECUTABLE AND NOT CMAKE_GENERATOR)
    message(STATUS "Tip: You can use Ninja for faster builds: cmake -G Ninja ..")
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Add src directory
message(STATUS "Adding src/ subdirectory")
add_subdirectory(src)
