#-------------------------------------------------------------------------------
# DAQDataFormats shared library
# Compiled from all *.cpp files; the *.cc files are standalone executables.
#-------------------------------------------------------------------------------
file(GLOB LIB_SOURCES "*.cpp")

add_library(DAQDataFormats SHARED ${LIB_SOURCES})

target_include_directories(DAQDataFormats
    PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_BINARY_DIR}/include>"
        "$<BUILD_INTERFACE:${PackageVersion_INCLUDE_DIR}>"
        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
)

target_link_libraries(DAQDataFormats
    PUBLIC
        Boost::system
        Boost::regex
        Boost::filesystem
        Boost::thread
        Boost::date_time
)
if(PackageVersion_LIBRARY)
    target_link_libraries(DAQDataFormats PUBLIC ${PackageVersion_LIBRARY})
endif()

target_compile_options(DAQDataFormats PRIVATE -Wall)

install(TARGETS DAQDataFormats
    LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
)

#-------------------------------------------------------------------------------
# Example executables
#-------------------------------------------------------------------------------
if(BUILD_EXAMPLES)
    foreach(_example FEBSimulatorExample DCMSimulatorExample)
        add_executable(${_example} ${_example}.cc)
        target_link_libraries(${_example} PRIVATE DAQDataFormats)
        install(TARGETS ${_example}
            RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
        )
    endforeach()
endif()
