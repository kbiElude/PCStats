# The PC side without any user interface, so that other front ends can use it.
add_library(Agent STATIC
            board_tcp_connection.cpp
            board_tcp_connection_manager.cpp
            board_udp_discovery_handler.cpp
            cpu_usage_collector.cpp
            disk_throughput_collector.cpp
            gpu_usage_collector.cpp
            host_stats_collector.cpp
            memory_usage_collector.cpp
            network_throughput_collector.cpp
            process_list_collector.cpp
            throughput_collector_base.cpp
            utils.cpp)

if(MSVC)
    target_compile_options(Agent PRIVATE /utf-8 /W4)
endif()

set_target_properties(Agent PROPERTIES FOLDER "PC")

# Windows would otherwise define min and max macros.
target_compile_definitions(Agent PRIVATE NOMINMAX)
target_link_libraries     (Agent PUBLIC Protocol dxgi iphlpapi ntdll pdh winmm)
