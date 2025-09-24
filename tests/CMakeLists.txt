# Use FetchContent for Catch2
include(FetchContent)
FetchContent_Declare(
  catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG v3.6.0   # latest stable
)
FetchContent_MakeAvailable(catch2)

# Test executable
add_executable(run_tests
    test_main.cpp
    test_core.cpp
)

target_link_libraries(run_tests PRIVATE gp_core Catch2::Catch2WithMain)

# Register with CTest
add_test(NAME run_tests COMMAND run_tests)
