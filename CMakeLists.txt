cmake_minimum_required(VERSION 3.21)

# NONE: the device compiler belongs to arduino-cli; C++ is enabled below for the PC.
project(PCStats NONE)

option(PCSTATS_BUILD_TESTS "Build the PC tests (downloads GoogleTest on first configure)" ON)

add_subdirectory(device)

if(WIN32)
    enable_language(CXX)

    set(CMAKE_CXX_STANDARD          17)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)

    add_subdirectory(protocol)
    add_subdirectory(win64)
endif()

if(PCSTATS_BUILD_TESTS)
    enable_testing  ()
    add_subdirectory(tests)
endif()
