#pragma once

#include "../app/i_window_controller.h"
#include "connecting_mockup.h"
#include "connection_result_mockup.h"
#include "password_mockup.h"
#include "types.h"

namespace PCStats::Device::Mockup
{
    // Stands in for the windows that exist only as mockups; their buttons lead from one to another.
    class MockupBrowser : public App::IWindowController
    {
    public:
        static constexpr uint32_t N_SCREENS = 4;

        // The exit function is called where the flow leads back to the network list.
        explicit MockupBrowser(const UI::Widgets::ActionFunc& in_on_exit_func);

        UI::Screens::IScreen& get_screen      ()                               override;
        UI::Screens::IScreen& get_screen      (const MockupScreen in_screen);
        MockupScreen          get_shown_screen()                         const;
        void                  on_enter        ()                               override;
        void                  show            (const MockupScreen in_screen);
        void                  tick            (const uint32_t     in_now_ms)   override;

    private:
        ConnectingMockup       m_connecting_mockup;
        uint32_t               m_connecting_start_ms = 0;
        ConnectionResultMockup m_failure_mockup;
        bool                   m_is_next_success     = true;
        bool                   m_is_timer_stale      = true;
        PasswordMockup         m_password_mockup;
        UI::Screens::IScreen*  m_screen_ptr_array[N_SCREENS];
        MockupScreen           m_shown_screen        = MockupScreen::PASSWORD;
        ConnectionResultMockup m_success_mockup;
    };
}
