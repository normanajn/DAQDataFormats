# FindCppUnit.cmake
# Locates the CppUnit testing framework.
#
# Imported targets:
#   CppUnit::CppUnit
#
# Result variables:
#   CppUnit_FOUND
#   CppUnit_INCLUDE_DIRS
#   CppUnit_LIBRARIES

find_path(CppUnit_INCLUDE_DIR
    NAMES cppunit/TestCase.h
    PATHS
        /usr/include
        /usr/local/include
        /opt/homebrew/include
        /opt/local/include
)

find_library(CppUnit_LIBRARY
    NAMES cppunit
    PATHS
        /usr/lib
        /usr/lib/x86_64-linux-gnu
        /usr/local/lib
        /opt/homebrew/lib
        /opt/local/lib
)

include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(CppUnit
    REQUIRED_VARS CppUnit_INCLUDE_DIR CppUnit_LIBRARY
)

if(CppUnit_FOUND)
    set(CppUnit_INCLUDE_DIRS "${CppUnit_INCLUDE_DIR}")
    set(CppUnit_LIBRARIES    "${CppUnit_LIBRARY}")

    if(NOT TARGET CppUnit::CppUnit)
        add_library(CppUnit::CppUnit UNKNOWN IMPORTED)
        set_target_properties(CppUnit::CppUnit PROPERTIES
            IMPORTED_LOCATION             "${CppUnit_LIBRARY}"
            INTERFACE_INCLUDE_DIRECTORIES "${CppUnit_INCLUDE_DIR}"
        )
    endif()
endif()

mark_as_advanced(CppUnit_INCLUDE_DIR CppUnit_LIBRARY)
