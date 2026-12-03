cmake_minimum_required(VERSION 3.21)

# NONE: the device compiler belongs to arduino-cli; tests/ enables C++ for the PC.
project(PCStats NONE)

option(PCSTATS_BUILD_TESTS "Build the PC tests (downloads GoogleTest on first configure)" ON)

add_subdirectory(device)

if(PCSTATS_BUILD_TESTS)
    enable_testing  ()
    add_subdirectory(tests)
endif()
