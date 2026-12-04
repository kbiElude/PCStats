#pragma once

#include "../debug/serial_remote_control.h"
#include "../stats/data_connection_handler.h"
#include "../stats/host_data_manager.h"
#include "../stats/mock_data_connection.h"
#include "../stats/stats_settings.h"
#include "../stats/ui_controllers/dashboard_controller.h"
#include "../ui/core/dirty_region_list.h"
#include "../ui/core/font_set.h"
#include "../ui/core/screen_renderer.h"
#include "../ui/core/touch_gesture_recognizer.h"
#include "../wifi/esp32_wifi_radio.h"
#include "../wifi/network_state_manager.h"
#include "../wifi/nvs_wifi_credential_store.h"
#include "../wifi/ui_controllers/connecting_controller.h"
#include "../wifi/ui_controllers/connection_result_controller.h"
#include "../wifi/ui_controllers/network_list_controller.h"
#include "../wifi/ui_controllers/password_controller.h"
#include "i_window_controller.h"
#include "screen_state_manager.h"

namespace PCStats::Device::App
{
    // Owns the display, the touch input and the windows, and decides which window is open.
    class Application
    {
    public:
        Application();

        bool init();
        void tick();

    private:
        // Network list, password, connecting, result, dashboard: the remote control numbers them in this order.
        static constexpr uint32_t N_WINDOWS = 5;

        void     apply_sample_rate     ();
        void     connect               (const Wifi::WifiCredentials&       in_credentials);
        void     connect_remembered    (const Wifi::WifiCredentials&       in_credentials);
        uint32_t get_open_window_index () const;
        void     handle_remote_command (const Debug::RemoteCommand&        in_command);
        void     handle_touch          ();
        void     on_connection_ended   ();
        void     on_network_chosen     (const Wifi::WifiNetwork&           in_network);
        void     open_dashboard        ();
        void     open_network_list     ();
        void     open_password_window  (const Wifi::WifiCredentials&       in_credentials);
        void     open_window           (IWindowController*                 in_window_ptr);
        void     start_data_connections();
        void     stop_data_connections ();
        void     update_display        ();

        Wifi::NvsWifiCredentialStore m_credential_store;
        UI::Core::FontSet            m_font_set;
        Wifi::Esp32WifiRadio         m_radio;

        // What the hosts send, and what feeds it: made-up PCs until the PC side exists, each handled in a thread of its
        // own. The handlers come last, so that they end before what they use is destroyed.
        Stats::HostDataManager       m_host_data_manager;
        Stats::MockDataConnection    m_desktop_connection;
        Stats::MockDataConnection    m_laptop_connection;
        Stats::MockDataConnection    m_server_connection;
        Stats::DataConnectionHandler m_desktop_handler;
        Stats::DataConnectionHandler m_laptop_handler;
        Stats::DataConnectionHandler m_server_handler;

        Wifi::UIControllers::ConnectingController       m_connecting_controller;
        Wifi::UIControllers::ConnectionResultController m_connection_result_controller;
        Stats::UIControllers::DashboardController       m_dashboard_controller;
        UI::Core::DirtyRegionList                       m_dirty;
        bool                                            m_is_ready                     = false;
        bool                                            m_is_remote_touched            = false;
        uint32_t                                        m_last_render_us               = 0;
        Wifi::UIControllers::NetworkListController      m_network_list_controller;
        Wifi::NetworkStateManager                       m_network_state_manager;
        Wifi::UIControllers::PasswordController         m_password_controller;
        Debug::SerialRemoteControl                      m_remote_control;
        UI::Core::Point                                 m_remote_position;
        UI::Core::ScreenRenderer                        m_renderer;
        IWindowController*                              m_requested_window_ptr         = nullptr;
        ScreenStateManager                              m_screen_state_manager;
        const UI::Screens::IScreen*                     m_shown_screen_ptr             = nullptr;
        Stats::StatsSettings                            m_stats_settings;
        UI::Core::TouchGestureRecognizer                m_touch_recognizer;
        IWindowController*                              m_window_ptr                   = nullptr;
        IWindowController*                              m_window_ptr_array[N_WINDOWS];
    };
}
