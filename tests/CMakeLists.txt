# PC tests of the PC code and of the device code that does not depend on Arduino.

set(INSTALL_GTEST          OFF CACHE BOOL "" FORCE)
set(gtest_force_shared_crt ON  CACHE BOOL "" FORCE)

include(FetchContent)
include(GoogleTest)

FetchContent_Declare(googletest
                     URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
                     DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_MakeAvailable(googletest)

set_target_properties(gmock gmock_main gtest gtest_main PROPERTIES FOLDER "External/GoogleTest")

set(DEVICE_DIR "${PROJECT_SOURCE_DIR}/device")

add_executable(DeviceTests
               "${DEVICE_DIR}/app/screen_state_manager.cpp"
               "${DEVICE_DIR}/hosts/host_tcp_connection.cpp"
               "${DEVICE_DIR}/hosts/host_tcp_connection_manager.cpp"
               "${DEVICE_DIR}/hosts/host_tcp_listener.cpp"
               "${DEVICE_DIR}/hosts/host_udp_discovery_handler.cpp"
               "${DEVICE_DIR}/stats/frame_pacer.cpp"
               "${DEVICE_DIR}/stats/host_data_manager.cpp"
               "${DEVICE_DIR}/stats/sample_aggregator.cpp"
               "${DEVICE_DIR}/stats/series_history.cpp"
               "${DEVICE_DIR}/stats/stats_settings.cpp"
               "${DEVICE_DIR}/stats/ui_controllers/dashboard_controller.cpp"
               "${DEVICE_DIR}/stats/ui_views/dashboard_view.cpp"
               "${DEVICE_DIR}/stats/utils.cpp"
               "${DEVICE_DIR}/ui/core/dirty_region_list.cpp"
               "${DEVICE_DIR}/ui/core/greyscale_painter.cpp"
               "${DEVICE_DIR}/ui/core/theme.cpp"
               "${DEVICE_DIR}/ui/core/touch_gesture_recognizer.cpp"
               "${DEVICE_DIR}/ui/core/utils.cpp"
               "${DEVICE_DIR}/ui/screens/screen_base.cpp"
               "${DEVICE_DIR}/ui/widgets/bar_chart.cpp"
               "${DEVICE_DIR}/ui/widgets/button.cpp"
               "${DEVICE_DIR}/ui/widgets/keyboard.cpp"
               "${DEVICE_DIR}/ui/widgets/keyboard_state.cpp"
               "${DEVICE_DIR}/ui/widgets/network_row.cpp"
               "${DEVICE_DIR}/ui/widgets/scroll_list.cpp"
               "${DEVICE_DIR}/ui/widgets/stat_list_item.cpp"
               "${DEVICE_DIR}/ui/widgets/stat_table.cpp"
               "${DEVICE_DIR}/ui/widgets/tab_strip.cpp"
               "${DEVICE_DIR}/ui/widgets/time_graph.cpp"
               "${DEVICE_DIR}/ui/widgets/widget_base.cpp"
               "${DEVICE_DIR}/wifi/network_state_manager.cpp"
               "${DEVICE_DIR}/wifi/persistent_connector.cpp"
               "${DEVICE_DIR}/wifi/ui_controllers/connecting_controller.cpp"
               "${DEVICE_DIR}/wifi/ui_controllers/connection_result_controller.cpp"
               "${DEVICE_DIR}/wifi/ui_controllers/network_list_controller.cpp"
               "${DEVICE_DIR}/wifi/ui_controllers/password_controller.cpp"
               "${DEVICE_DIR}/wifi/ui_views/connecting_view.cpp"
               "${DEVICE_DIR}/wifi/ui_views/connection_result_view.cpp"
               "${DEVICE_DIR}/wifi/ui_views/network_list_view.cpp"
               "${DEVICE_DIR}/wifi/ui_views/password_view.cpp"
               "${DEVICE_DIR}/wifi/wifi_connector.cpp"
               "${DEVICE_DIR}/wifi/wifi_link_monitor.cpp"
               "${DEVICE_DIR}/wifi/wifi_scanner.cpp"
               test_connection_windows.cpp
               test_dashboard_controller.cpp
               test_fit_text.cpp
               test_host_data_manager.cpp
               test_pc_link.cpp
               test_stat_collectors.cpp
               test_keyboard.cpp
               test_message_codec.cpp
               test_network_list_controller.cpp
               test_password_controller.cpp
               test_persistent_connector.cpp
               test_screen_base.cpp
               test_scroll_list.cpp
               test_stats.cpp
               test_tcp_connection.cpp
               test_touch_gesture_recognizer.cpp
               test_wifi_connector.cpp
               test_wifi_link_monitor.cpp
               test_wifi_scanner.cpp)

if(MSVC)
    target_compile_options(DeviceTests PRIVATE /utf-8 /W4)
endif()

set_target_properties(DeviceTests PROPERTIES FOLDER "Tests")

target_include_directories(DeviceTests PRIVATE "${DEVICE_DIR}" "${PROJECT_SOURCE_DIR}")
target_link_libraries     (DeviceTests PRIVATE Agent Protocol GTest::gtest_main)

gtest_discover_tests(DeviceTests)
