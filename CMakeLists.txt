cmake_minimum_required(VERSION 3.10)
project(PerlinNoise VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set compiler flags
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -O2")

# Include GNUInstallDirs for standard installation paths
include(GNUInstallDirs)

# Create the main noise library
add_library(noise STATIC
    src/noise.cpp
)

# Set include directories
target_include_directories(noise PUBLIC 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

# Create the example executable
add_executable(example
    src/example.cpp
)

# Create the test executable
add_executable(test_noise
    src/test_production.cpp
)

# Link the libraries
target_link_libraries(example noise)
target_link_libraries(test_noise noise)

# Set output directories
set_target_properties(noise PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
)

set_target_properties(example PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

set_target_properties(test_noise PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Install targets
install(TARGETS noise
    EXPORT PerlinNoiseTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# Install headers
install(DIRECTORY src/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    FILES_MATCHING PATTERN "*.h"
)

# Install export targets
install(EXPORT PerlinNoiseTargets
    NAMESPACE PerlinNoise::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/PerlinNoise
)

# Create and install config file
include(CMakePackageConfigHelpers)
configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/PerlinNoiseConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/PerlinNoiseConfig.cmake"
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/PerlinNoise
)

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/PerlinNoiseConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY AnyNewerVersion
)

install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/PerlinNoiseConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/PerlinNoiseConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/PerlinNoise
)