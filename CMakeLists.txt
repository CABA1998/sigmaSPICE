cmake_minimum_required(VERSION 3.16)
project(sigmaSPICE VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Warnings are teachers: keep them on and treat them seriously.
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Wshadow -Wconversion)
endif()

# Core engine library. Source files are added here as each milestone lands.
add_library(sigmaspice_core INTERFACE)
target_include_directories(sigmaspice_core INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Command-line driver.
add_executable(sigmaspice src/main.cpp)
target_link_libraries(sigmaspice PRIVATE sigmaspice_core)

# Tests (plain C++, no external framework).
enable_testing()
add_executable(sigmaspice_tests tests/test_main.cpp)
target_link_libraries(sigmaspice_tests PRIVATE sigmaspice_core)
target_include_directories(sigmaspice_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/tests)
add_test(NAME unit_tests COMMAND sigmaspice_tests)
