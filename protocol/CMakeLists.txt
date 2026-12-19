# The library for the PC. The firmware gets the same sources through the assembled sketch.
add_library(Protocol STATIC
            message_decoder.cpp
            message_encoder.cpp
            tcp_connection.cpp
            tcp_message_channel.cpp
            utils.cpp)

if(MSVC)
    target_compile_options(Protocol PRIVATE /utf-8 /W4)
endif()

set_target_properties(Protocol PROPERTIES FOLDER "Shared")

target_include_directories(Protocol PUBLIC "${PROJECT_SOURCE_DIR}")

if(WIN32)
    target_link_libraries(Protocol PUBLIC ws2_32)
endif()
