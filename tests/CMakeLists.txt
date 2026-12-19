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

add_executable(PCStatsTests
               fake_wifi_credential_store.h
               fake_wifi_radio.h
               test_connection_windows.cpp
               test_dashboard_controller.cpp
               test_fit_text.cpp
               test_host_data_manager.cpp
               test_keyboard.cpp
               test_message_codec.cpp
               test_network_list_controller.cpp
               test_password_controller.cpp
               test_pc_link.cpp
               test_persistent_connector.cpp
               test_screen_base.cpp
               test_scroll_list.cpp
               test_stat_collectors.cpp
               test_stats.cpp
               test_tcp_connection.cpp
               test_touch_gesture_recognizer.cpp
               test_wifi_connector.cpp
               test_wifi_link_monitor.cpp
               test_wifi_scanner.cpp
               text_recording_painter.h)

pcstats_show_source_tree(PCStatsTests "${CMAKE_CURRENT_SOURCE_DIR}")

set_target_properties(PCStatsTests PROPERTIES FOLDER "Tests")

if(MSVC)
    target_compile_options(PCStatsTests PRIVATE /utf-8 /W4)
endif()

target_link_libraries(PCStatsTests PRIVATE DeviceLogic HostStatsAgent Protocol GTest::gtest_main)

gtest_discover_tests(PCStatsTests)
