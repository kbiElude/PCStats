cmake_minimum_required(VERSION 3.21)

# NONE: the device compiler belongs to arduino-cli; C++ is enabled below for the PC.
project(PCStats NONE)

option(PCSTATS_BUILD_TESTS "Build the PC tests (downloads GoogleTest on first configure)" ON)

add_subdirectory(device)

if(WIN32)
    enable_language(CXX)

    set(CMAKE_CXX_STANDARD          17)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)

    # What cmake --install gathers stays in the repository, not under Program Files.
    if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
        set(CMAKE_INSTALL_PREFIX "${PROJECT_SOURCE_DIR}/build_final" CACHE PATH "Where cmake --install puts the program" FORCE)
    endif()

    add_subdirectory(protocol)
    add_subdirectory(win64)

    install(FILES README.md
            DESTINATION .)
endif()

if(PCSTATS_BUILD_TESTS)
    enable_testing  ()
    add_subdirectory(tests)
endif()
