#pragma once

#include "../debug/serial_remote_control.h"
#include "../mockup/mockup_browser.h"
#include "../ui/core/dirty_region_list.h"
#include "../ui/core/font_set.h"
#include "../ui/core/screen_renderer.h"
#include "../ui/core/touch_gesture_recognizer.h"
#include "../wifi/esp32_wifi_radio.h"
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
        uint32_t get_open_screen_index() const;
        void     handle_remote_command(const Debug::RemoteCommand& in_command);
        void     handle_touch         ();
        void     on_network_chosen    (const Wifi::WifiNetwork&    in_network);
        void     open_mockup          (const Mockup::MockupScreen  in_screen);
        void     open_window          (IWindowController*          in_window_ptr);
        void     send_remote_frame    (const uint32_t              in_screen_index);
        void     show_remote_screen   (const uint32_t              in_screen_index);
        void     update_display       ();

        UI::Core::FontSet    m_font_set;
        Wifi::Esp32WifiRadio m_radio;

        UI::Core::DirtyRegionList                  m_dirty;
        bool                                       m_is_ready                = false;
        bool                                       m_is_remote_touched       = false;
        uint32_t                                   m_last_render_us          = 0;
        Mockup::MockupBrowser                      m_mockup_browser;
        Wifi::UIControllers::NetworkListController m_network_list_controller;
        Wifi::UIControllers::PasswordController    m_password_controller;
        Debug::SerialRemoteControl                 m_remote_control;
        UI::Core::Point                            m_remote_position;
        UI::Core::ScreenRenderer                   m_renderer;
        IWindowController*                         m_requested_window_ptr    = nullptr;
        const UI::Screens::IScreen*                m_shown_screen_ptr        = nullptr;
        UI::Core::TouchGestureRecognizer           m_touch_recognizer;
        IWindowController*                         m_window_ptr              = nullptr;
    };
}
