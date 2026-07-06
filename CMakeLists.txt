cmake_minimum_required(VERSION 3.24)

# Define the project and version
project(SentinelGrid VERSION 1.0.0 LANGUAGES CXX)

# Enforce C++23 standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable aggressive warnings for clean code
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic -Werror=return-type")

# Optimization flags for Release builds
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG -march=native -mtune=native")

# Include FetchContent to handle external dependencies automatically
include(FetchContent)

# ------------------------------------------------------------------------------
# DEPENDENCIES
# ------------------------------------------------------------------------------

# Fetch GoogleTest
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.14.0
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Fetch Google Benchmark
FetchContent_Declare(
    googlebenchmark
    GIT_REPOSITORY https://github.com/google/benchmark.git
    GIT_TAG        v1.8.3
)
set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "Disable benchmark tests" FORCE)
set(BENCHMARK_ENABLE_INSTALL OFF CACHE BOOL "Disable benchmark install" FORCE)
FetchContent_MakeAvailable(googlebenchmark)

# ------------------------------------------------------------------------------
# CORE LIBRARY
# ------------------------------------------------------------------------------

# Define the include directories
set(INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)
include_directories(${INCLUDE_DIR})

# Compile the core logic into a static library for easy linking
add_library(SentinelGridCore STATIC
    src/Grid.cpp
    src/Drone.cpp
    src/IncidentManager.cpp
    src/SimulationEngine.cpp
)
target_include_directories(SentinelGridCore PUBLIC ${INCLUDE_DIR})

# ------------------------------------------------------------------------------
# EXECUTABLES
# ------------------------------------------------------------------------------

# 1. Main Simulation Executable (CSV Exporter)
add_executable(SentinelGrid_Sim src/main.cpp)
target_link_libraries(SentinelGrid_Sim PRIVATE SentinelGridCore)

# 2. Unit Tests Executable (GTest)
# Ensure your test file is located at tests/SimulationTests.cpp
add_executable(SentinelGrid_Tests tests/SimulationTests.cpp)
target_link_libraries(SentinelGrid_Tests PRIVATE 
    SentinelGridCore 
    GTest::gtest_main
)

# Optional: Add a dedicated benchmark executable if you write custom micro-benchmarks
# add_executable(SentinelGrid_Bench benchmarks/MicroBenchmarks.cpp)
# target_link_libraries(SentinelGrid_Bench PRIVATE SentinelGridCore benchmark::benchmark)

# ------------------------------------------------------------------------------
# DOXYGEN DOCUMENTATION
# ------------------------------------------------------------------------------

find_package(Doxygen)
if (DOXYGEN_FOUND)
    # Automatically generate docs if Doxygen is installed on the system
    set(DOXYGEN_IN_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR})
    set(DOXYGEN_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/docs)
    set(DOXYGEN_GENERATE_HTML YES)
    set(DOXYGEN_GENERATE_LATEX NO)
    
    doxygen_add_docs(
        generate_docs
        ${INCLUDE_DIR} src
        COMMENT "Generating HTML documentation via Doxygen"
    )
else()
    message(WARNING "Doxygen need to be installed to generate the HTML documentation")
endif()