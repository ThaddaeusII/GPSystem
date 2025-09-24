# Core engine library
add_library(gp_core
    core/empty.cpp
    io/empty.cpp
    utils/empty.cpp
)

target_include_directories(gp_core PUBLIC
    ${PROJECT_SOURCE_DIR}/include
)

# Link third-party if needed
target_include_directories(gp_core PUBLIC
    ${PROJECT_SOURCE_DIR}/src/third-party/Empirical/include
)