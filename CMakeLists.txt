cmake_minimum_required(VERSION 3.14)

project(DAQDataFormats VERSION 4.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#-------------------------------------------------------------------------------
# Build options
#-------------------------------------------------------------------------------
option(BUILD_EXAMPLES  "Build FEBSimulator/DCMSimulator example programs" ON)
option(BUILD_TESTS     "Build integration test programs (cxx/test/)"      ON)
option(BUILD_UNITTESTS "Build CppUnit unit tests (cxx/unittest/)"         ON)

#-------------------------------------------------------------------------------
# Required dependencies
#-------------------------------------------------------------------------------
find_package(Boost REQUIRED COMPONENTS
    system
    regex
    filesystem
    thread
    date_time
)

#-------------------------------------------------------------------------------
# Optional: PackageVersion (NOvA/Fermilab utility for parsing CVS revision tags)
# Falls back to the bundled header-only implementation when not found.
#-------------------------------------------------------------------------------
find_path(PackageVersion_INCLUDE_DIR
    NAMES PackageVersion/PackageVersion.h
    DOC   "Path to PackageVersion headers"
)
find_library(PackageVersion_LIBRARY
    NAMES PackageVersion
    DOC   "PackageVersion library"
)

if(PackageVersion_INCLUDE_DIR AND PackageVersion_LIBRARY)
    message(STATUS "Found PackageVersion: ${PackageVersion_LIBRARY}")
    set(PackageVersion_FOUND TRUE)
else()
    message(STATUS "PackageVersion not found -- using bundled fallback (cmake/PackageVersion/)")
    set(PackageVersion_FOUND     FALSE)
    set(PackageVersion_INCLUDE_DIR "${CMAKE_SOURCE_DIR}/cmake/PackageVersion")
    set(PackageVersion_LIBRARY  "")
endif()

#-------------------------------------------------------------------------------
# Optional: CppUnit (required only for unit tests)
#-------------------------------------------------------------------------------
if(BUILD_UNITTESTS)
    list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")
    find_package(CppUnit)
    if(NOT CppUnit_FOUND)
        message(STATUS "CppUnit not found -- disabling unit tests (BUILD_UNITTESTS=OFF)")
        set(BUILD_UNITTESTS OFF)
    endif()
endif()

#-------------------------------------------------------------------------------
# Optional: messagefacility + NovaDAQUtilities (required by the unit-test runner)
#-------------------------------------------------------------------------------
if(BUILD_UNITTESTS)
    find_package(messagefacility CONFIG QUIET)
    find_path(NovaDAQUtilities_INCLUDE_DIR
        NAMES NovaDAQUtilities/LocationUtils.h
        DOC   "Path to NovaDAQUtilities headers"
    )
    find_library(NovaDAQUtilities_LIBRARY NAMES NovaDAQUtilities)

    if(NOT messagefacility_FOUND OR NOT NovaDAQUtilities_INCLUDE_DIR)
        message(STATUS "messagefacility or NovaDAQUtilities not found -- disabling unit tests")
        set(BUILD_UNITTESTS OFF)
    endif()
endif()

#-------------------------------------------------------------------------------
# Include-path setup
#
# Headers in cxx/include/ are accessed throughout the codebase as
#   #include "DAQDataFormats/<header>.h"
# We satisfy this by creating a symlink
#   <build>/include/DAQDataFormats  ->  <source>/cxx/include
# and adding <build>/include to the global include path.
#-------------------------------------------------------------------------------
file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/include")
if(NOT EXISTS "${CMAKE_BINARY_DIR}/include/DAQDataFormats")
    execute_process(
        COMMAND ${CMAKE_COMMAND} -E create_symlink
            "${CMAKE_SOURCE_DIR}/cxx/include"
            "${CMAKE_BINARY_DIR}/include/DAQDataFormats"
    )
endif()

include_directories(
    "${CMAKE_BINARY_DIR}/include"
    "${PackageVersion_INCLUDE_DIR}"
)

#-------------------------------------------------------------------------------
# Subdirectories
#-------------------------------------------------------------------------------
add_subdirectory(cxx)

#-------------------------------------------------------------------------------
# Installation
#-------------------------------------------------------------------------------
include(GNUInstallDirs)

# Install headers preserving their layout under <prefix>/include/DAQDataFormats/
install(
    DIRECTORY   cxx/include/
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/DAQDataFormats"
    FILES_MATCHING
        PATTERN "*.h"
        PATTERN "*.inc"
)
