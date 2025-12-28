cmake_minimum_required(VERSION 3.10)
project(star-wanderer CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0 -Wall -Wextra")
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -Wall -Wextra")

# Set default build type to Debug if not specified
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# Add source directories
set(INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)
set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
set(TESTS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/tests)

include_directories(${INCLUDE_DIR})

# Find packages using pkg-config
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)

# GLM is header-only, find it in standard include paths
find_path(GLM_INCLUDE_DIR glm/glm.hpp)
if(NOT GLM_INCLUDE_DIR)
    message(FATAL_ERROR "GLM not found. Install with: sudo apt-get install libglm-dev")
endif()
include_directories(${GLM_INCLUDE_DIR})

include_directories(${SDL2_INCLUDE_DIRS})
link_directories(${SDL2_LIBRARY_DIRS})

# Collect all source files EXCEPT main.cpp
file(GLOB_RECURSE SOURCES "${SRC_DIR}/*.cpp")
list(REMOVE_ITEM SOURCES "${SRC_DIR}/main.cpp")

# Create main executable
add_executable(star-wanderer ${SOURCES} ${SRC_DIR}/main.cpp)

# Link libraries
target_link_libraries(star-wanderer ${SDL2_LIBRARIES})

# Include testing
enable_testing()

# Find Google Test or use a fallback for unit tests
find_package(GTest QUIET)
if(NOT GTEST_FOUND)
    message(STATUS "GTest not found. Tests will not be built.")
    message(STATUS "To enable tests, install Google Test: sudo apt-get install libgtest-dev")
else()
    file(GLOB_RECURSE TEST_SOURCES "${TESTS_DIR}/*.cpp")
    add_executable(star-wanderer-tests ${SOURCES} ${TEST_SOURCES})
    target_link_libraries(star-wanderer-tests GTest::GTest GTest::Main ${SDL2_LIBRARIES})
    add_test(NAME GameTests COMMAND star-wanderer-tests)
endif()

# Windows cross-compilation support
if(WIN32 OR CMAKE_CROSSCOMPILING)
    message(STATUS "Configuring for Windows")
endif()

# Create assets directory if it doesn't exist
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/assets)

# Copy assets to build directory
add_custom_target(copy-assets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets
    ${CMAKE_BINARY_DIR}/assets)

add_dependencies(star-wanderer copy-assets)
