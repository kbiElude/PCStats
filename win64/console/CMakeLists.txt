add_executable(PCStatsConsole
               command_line_parser.cpp
               command_line_parser.h
               console_status_printer.cpp
               console_status_printer.h
               main.cpp
               utils.cpp
               utils.h)

if(MSVC)
    target_compile_options(PCStatsConsole PRIVATE /utf-8 /W4)
endif()

pcstats_show_source_tree(PCStatsConsole "${CMAKE_CURRENT_SOURCE_DIR}")

set_target_properties(PCStatsConsole PROPERTIES FOLDER "PC")

target_link_libraries(PCStatsConsole PRIVATE HostStatsAgent)

install(TARGETS PCStatsConsole
        RUNTIME DESTINATION .)

# The Visual C++ runtime goes next to the program, so that the folder works on a PC without it.
set(CMAKE_INSTALL_SYSTEM_RUNTIME_DESTINATION .)
include(InstallRequiredSystemLibraries)
