# The library for the PC. The firmware gets the same sources through the assembled sketch.
add_library(Protocol STATIC
            message_decoder.cpp
            message_decoder.h
            message_encoder.cpp
            message_encoder.h
            native_socket.h
            tcp_connection.cpp
            tcp_connection.h
            tcp_message_channel.cpp
            tcp_message_channel.h
            types.h
            utils.cpp
            utils.h)

if(MSVC)
    target_compile_options(Protocol PRIVATE /utf-8 /W4)
endif()

pcstats_show_source_tree(Protocol "${CMAKE_CURRENT_SOURCE_DIR}")

set_target_properties(Protocol PROPERTIES FOLDER "Shared")

target_include_directories(Protocol PUBLIC "${PROJECT_SOURCE_DIR}")

if(WIN32)
    target_link_libraries(Protocol PUBLIC ws2_32)
endif()
