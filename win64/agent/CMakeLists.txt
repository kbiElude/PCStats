# The PC side without any user interface, so that other front ends can use it.
add_library(HostStatsAgent STATIC
            board_tcp_connection.cpp
            board_tcp_connection.h
            board_tcp_connection_manager.cpp
            board_tcp_connection_manager.h
            board_udp_discovery_handler.cpp
            board_udp_discovery_handler.h
            cpu_usage_collector.cpp
            cpu_usage_collector.h
            disk_throughput_collector.cpp
            disk_throughput_collector.h
            gpu_usage_collector.cpp
            gpu_usage_collector.h
            host_stats_collector.cpp
            host_stats_collector.h
            i_stat_collector.h
            memory_usage_collector.cpp
            memory_usage_collector.h
            network_throughput_collector.cpp
            network_throughput_collector.h
            process_list_collector.cpp
            process_list_collector.h
            throughput_collector_base.cpp
            throughput_collector_base.h
            types.h
            utils.cpp
            utils.h)

if(MSVC)
    target_compile_options(HostStatsAgent PRIVATE /utf-8 /W4)
endif()

pcstats_show_source_tree(HostStatsAgent "${CMAKE_CURRENT_SOURCE_DIR}")

set_target_properties(HostStatsAgent PROPERTIES FOLDER "PC")

# Windows would otherwise define min and max macros.
target_compile_definitions(HostStatsAgent PRIVATE NOMINMAX)
target_link_libraries     (HostStatsAgent PUBLIC Protocol dxgi iphlpapi ntdll pdh winmm)
