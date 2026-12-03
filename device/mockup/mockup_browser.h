#pragma once

#include "../debug/serial_screenshot_sender.h"
#include "../ui/core/font_set.h"
#include "../ui/core/screen_renderer.h"
#include "connecting_mockup.h"
#include "connection_result_mockup.h"
#include "network_list_mockup.h"
#include "password_mockup.h"

namespace PCStats::Device::Mockup
{
    // Shows the mockups one at a time; a tap advances to the next.
    class MockupBrowser
    {
    public:
        MockupBrowser();

        bool init();
        void tick();

    private:
        static constexpr uint32_t N_SCREENS = 5;

        ConnectingMockup              m_connecting_mockup;
        uint32_t                      m_current_index = 0;
        ConnectionResultMockup        m_failure_mockup;
        UI::Core::FontSet             m_font_set;
        bool                          m_is_ready      = false;
        NetworkListMockup             m_network_list_mockup;
        PasswordMockup                m_password_mockup;
        UI::Core::ScreenRenderer      m_renderer;
        const UI::Screens::IScreen*   m_screen_ptr_array[N_SCREENS];
        Debug::SerialScreenshotSender m_screenshot_sender;
        ConnectionResultMockup        m_success_mockup;
    };
}
