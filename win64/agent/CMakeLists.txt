# The PC side without any user interface, so that other front ends can use it.
add_library(Agent STATIC
            board_tcp_connection.cpp
            board_tcp_connection_manager.cpp
            board_udp_discovery_handler.cpp
            cpu_usage_collector.cpp
            host_stats_collector.cpp
            memory_usage_collector.cpp
            utils.cpp)

if(MSVC)
    target_compile_options(Agent PRIVATE /utf-8 /W4)
endif()

target_link_libraries(Agent PUBLIC Protocol iphlpapi winmm)
