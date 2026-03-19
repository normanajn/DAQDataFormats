add_subdirectory(src)

if(BUILD_TESTS)
    add_subdirectory(test)
endif()

if(BUILD_UNITTESTS)
    add_subdirectory(unittest)
endif()
