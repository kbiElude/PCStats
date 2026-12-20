cmake_minimum_required(VERSION 3.21)

# NONE: the device compiler belongs to arduino-cli; C++ is enabled below for the PC.
project(PCStats NONE)

option(PCSTATS_BUILD_TESTS "Build the PC tests (downloads GoogleTest on first configure)" ON)

# Visual Studio shows the targets in folders; the ones CMake adds itself (ALL_BUILD, INSTALL...) go to a folder called CMake.
set_property(GLOBAL PROPERTY USE_FOLDERS               ON)
set_property(GLOBAL PROPERTY PREDEFINED_TARGETS_FOLDER "CMake")

include(cmake/source_tree.cmake)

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
    add_subdirectory(device_logic)
    add_subdirectory(win64)

    # What F5 runs in Visual Studio.
    set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT PCStatsConsole)

    install(FILES README.md
            DESTINATION .)

    # A release is built only when this component is asked for, after cmake --install: a folder and a zip with the program,
    # the firmware image, the docs and the licenses.
    install(CODE "
        set(FIRMWARE_IMAGE [==[${PCSTATS_FIRMWARE_IMAGE}]==])
        set(REPOSITORY_DIR [==[${PROJECT_SOURCE_DIR}]==])
"
            COMPONENT release
            EXCLUDE_FROM_ALL)
    install(SCRIPT "${PROJECT_SOURCE_DIR}/cmake/make_release.cmake"
            COMPONENT release
            EXCLUDE_FROM_ALL)
endif()

if(PCSTATS_BUILD_TESTS)
    enable_testing  ()
    add_subdirectory(tests)
endif()
