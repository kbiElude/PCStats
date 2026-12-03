#pragma once

#include "../debug/serial_remote_control.h"
#include "../ui/core/dirty_region_list.h"
#include "../ui/core/font_set.h"
#include "../ui/core/screen_renderer.h"
#include "../ui/core/touch_gesture_recognizer.h"
#include "connecting_mockup.h"
#include "connection_result_mockup.h"
#include "network_list_mockup.h"
#include "password_mockup.h"
#include "types.h"

namespace PCStats::Device::Mockup
{
    // Runs the mockups: their buttons lead from one to another.
    class MockupBrowser
    {
    public:
        MockupBrowser();

        bool init();
        void tick();

    private:
        static constexpr uint32_t N_SCREENS = 5;

        void advance_connecting   ();
        void handle_remote_command(const Debug::RemoteCommand& in_command);
        void handle_touch         ();
        void request_screen       (const MockupScreen          in_screen);
        void show_requested_screen();

        ConnectingMockup                 m_connecting_mockup;
        uint32_t                         m_connecting_start_ms = 0;
        MockupScreen                     m_current_screen      = MockupScreen::NETWORK_LIST;
        UI::Core::DirtyRegionList        m_dirty;
        ConnectionResultMockup           m_failure_mockup;
        UI::Core::FontSet                m_font_set;
        bool                             m_has_screen_request  = false;
        bool                             m_is_next_success     = true;
        bool                             m_is_ready            = false;
        bool                             m_is_remote_touched   = false;
        NetworkListMockup                m_network_list_mockup;
        PasswordMockup                   m_password_mockup;
        Debug::SerialRemoteControl       m_remote_control;
        UI::Core::Point                  m_remote_position;
        UI::Core::ScreenRenderer         m_renderer;
        MockupScreen                     m_requested_screen    = MockupScreen::NETWORK_LIST;
        UI::Screens::IScreen*            m_screen_ptr_array[N_SCREENS];
        ConnectionResultMockup           m_success_mockup;
        UI::Core::TouchGestureRecognizer m_touch_recognizer;
    };
}
