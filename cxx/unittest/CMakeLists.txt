#-------------------------------------------------------------------------------
# Unit-test support library
# All *.cpp files in this directory are compiled into a static library that the
# test runner links against.
#-------------------------------------------------------------------------------
file(GLOB UNITTEST_LIB_SOURCES "*.cpp")

add_library(DAQDataFormatsunittest STATIC ${UNITTEST_LIB_SOURCES})

target_include_directories(DAQDataFormatsunittest
    PUBLIC
        "${CMAKE_BINARY_DIR}/include"
        "${PackageVersion_INCLUDE_DIR}"
        "${CppUnit_INCLUDE_DIRS}"
        "${NovaDAQUtilities_INCLUDE_DIR}"
        "$<TARGET_PROPERTY:messagefacility::MF_MessageLogger,INTERFACE_INCLUDE_DIRECTORIES>"
)

target_link_libraries(DAQDataFormatsunittest
    PUBLIC
        DAQDataFormats
        ${CppUnit_LIBRARIES}
)

#-------------------------------------------------------------------------------
# Unit-test runner executable  (ddfunittest.cc)
# The runner initialises MessageFacility and executes all registered CppUnit
# suites, so it requires both messagefacility and NovaDAQUtilities.
#-------------------------------------------------------------------------------
file(GLOB UNITTEST_RUNNER_SOURCES "*.cc")

foreach(_src ${UNITTEST_RUNNER_SOURCES})
    get_filename_component(_name ${_src} NAME_WE)

    add_executable(${_name} ${_src})

    target_link_libraries(${_name}
        PRIVATE
            DAQDataFormatsunittest
            DAQDataFormats
            ${CppUnit_LIBRARIES}
            messagefacility::MF_MessageLogger
            ${NovaDAQUtilities_LIBRARY}
    )

    add_test(NAME ${_name} COMMAND ${_name})
endforeach()

enable_testing()
