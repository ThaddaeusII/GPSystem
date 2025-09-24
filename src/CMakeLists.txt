# Print status
message(STATUS "Configuring src/ directory")

# --- Header-only library target ---
add_library(GPSystemCore INTERFACE)
message(STATUS "Created INTERFACE library GPSystemCore (header-only)")

# Include directories
set(Empirical_INCLUDE "${PROJECT_SOURCE_DIR}/third-party/Empirical/include")
target_include_directories(GPSystemCore INTERFACE
    ${PROJECT_SOURCE_DIR}/include
    ${Empirical_INCLUDE}
)

message(STATUS "Include directories for GPSystemCore:")
message(STATUS "  ${PROJECT_SOURCE_DIR}/include")
message(STATUS "  ${Empirical_INCLUDE}")

# --- Executable targets ---

if(BUILD_NATIVE)
    add_executable(NativeSystem terminal_main.cpp)
    target_link_libraries(NativeSystem PRIVATE GPSystemCore)
    target_compile_options(NativeSystem PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(BUILD_WEB)
    add_executable(WebSystem web_main.cpp)
    target_link_libraries(WebSystem PRIVATE GPSystemCore)
    target_compile_options(WebSystem PRIVATE -Wall -Wextra -Wpedantic)
endif()
