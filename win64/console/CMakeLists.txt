add_executable(PCStatsConsole
               command_line_parser.cpp
               console_status_printer.cpp
               main.cpp
               utils.cpp)

if(MSVC)
    target_compile_options(PCStatsConsole PRIVATE /utf-8 /W4)
endif()

target_link_libraries(PCStatsConsole PRIVATE Agent)
