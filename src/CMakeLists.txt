# Print status
message(STATUS "Configuring src/ directory")

# Core, utils, io source files
file(GLOB_RECURSE CORE_SOURCES core/*.cpp)
file(GLOB_RECURSE UTILS_SOURCES utils/*.cpp)
file(GLOB_RECURSE IO_SOURCES io/*.cpp)

message(STATUS "Found core sources: ${CORE_SOURCES}")
message(STATUS "Found utils sources: ${UTILS_SOURCES}")
message(STATUS "Found io sources: ${IO_SOURCES}")

# Combine all sources
set(SYSTEM_SOURCES
    ${CORE_SOURCES}
    ${UTILS_SOURCES}
    ${IO_SOURCES}
)

# Define the core library
add_library(SystemCore ${SYSTEM_SOURCES})
message(STATUS "Created library SystemCore with ${SYSTEM_SOURCES}")

# Include directories
set(Empirical_INCLUDE "${PROJECT_SOURCE_DIR}/third-party/Empirical/include")
target_include_directories(SystemCore PUBLIC
    ${PROJECT_SOURCE_DIR}/include
    ${Empirical_INCLUDE}
)

message(STATUS "Include directories for SystemCore:")
message(STATUS "  ${PROJECT_SOURCE_DIR}/include")
message(STATUS "  ${Empirical_INCLUDE}")

# Optional: compiler warnings
target_compile_options(SystemCore PRIVATE -Wall -Wextra -Wpedantic)

# --- Executable target ---
add_executable(NativeSystemExecutable main.cpp)
target_link_libraries(NativeSystemExecutable PRIVATE SystemCore)

# Place the executable in build/native/bin/
set_target_properties(NativeSystemExecutable PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)