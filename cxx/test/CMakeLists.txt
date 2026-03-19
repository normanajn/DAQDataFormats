#-------------------------------------------------------------------------------
# Integration test programs
# Each *.cc file in this directory becomes its own executable linked against
# the DAQDataFormats library.
#-------------------------------------------------------------------------------
file(GLOB TEST_SOURCES "*.cc")

foreach(_src ${TEST_SOURCES})
    get_filename_component(_name ${_src} NAME_WE)
    add_executable(${_name} ${_src})
    target_link_libraries(${_name} PRIVATE DAQDataFormats)
endforeach()
