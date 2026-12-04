#pragma once

#include "../debug/serial_remote_control.h"
#include "../stats/mock_stats_source.h"
#include "../stats/ui_controllers/dashboard_controller.h"
#include "../ui/core/dirty_region_list.h"
#include "../ui/core/font_set.h"
#include "../ui/core/screen_renderer.h"
#include "../ui/core/touch_gesture_recognizer.h"
#include "../wifi/esp32_wifi_radio.h"
#include "../wifi/nvs_wifi_credential_store.h"
#include "../wifi/ui_controllers/connecting_controller.h"
#include "../wifi/ui_controllers/connection_result_controller.h"
#include "../wifi/ui_controllers/network_list_controller.h"
#include "../wifi/ui_controllers/password_controller.h"
#include "i_window_controller.h"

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

        void     connect              (const Wifi::WifiCredentials&       in_credentials);
        void     connect_remembered   (const Wifi::WifiCredentials&       in_credentials);
        uint32_t get_open_window_index() const;
        void     handle_remote_command(const Debug::RemoteCommand&        in_command);
        void     handle_touch         ();
        void     on_connection_ended  (const Wifi::WifiConnectionOutcome& in_outcome);
        void     on_network_chosen    (const Wifi::WifiNetwork&           in_network);
        void     open_dashboard       ();
        void     open_network_list    ();
        void     open_password_window (const Wifi::WifiCredentials&       in_credentials);
        void     open_window          (IWindowController*                 in_window_ptr);
        void     update_display       ();

        Wifi::NvsWifiCredentialStore m_credential_store;
        UI::Core::FontSet            m_font_set;
        Wifi::Esp32WifiRadio         m_radio;
        // Made-up PCs until the PC side exists.
        Stats::MockStatsSource       m_stats_source;

        Wifi::UIControllers::ConnectingController       m_connecting_controller;
        Wifi::UIControllers::ConnectionResultController m_connection_result_controller;
        Stats::UIControllers::DashboardController       m_dashboard_controller;
        UI::Core::DirtyRegionList                       m_dirty;
        bool                                            m_is_connected                 = false;
        bool                                            m_is_ready                     = false;
        bool                                            m_is_remote_touched            = false;
        uint32_t                                        m_last_render_us               = 0;
        Wifi::UIControllers::NetworkListController      m_network_list_controller;
        Wifi::UIControllers::PasswordController         m_password_controller;
        Debug::SerialRemoteControl                      m_remote_control;
        UI::Core::Point                                 m_remote_position;
        UI::Core::ScreenRenderer                        m_renderer;
        IWindowController*                              m_requested_window_ptr         = nullptr;
        const UI::Screens::IScreen*                     m_shown_screen_ptr             = nullptr;
        UI::Core::TouchGestureRecognizer                m_touch_recognizer;
        IWindowController*                              m_window_ptr                   = nullptr;
        IWindowController*                              m_window_ptr_array[N_WINDOWS];
    };
}
