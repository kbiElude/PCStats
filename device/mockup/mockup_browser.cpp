#include "mockup_browser.h"

#include <M5Unified.h>

PCStats::Device::Mockup::MockupBrowser::MockupBrowser()
    :m_failure_mockup  (/* in_is_success */ false),
     m_renderer        (m_font_set),
     m_screen_ptr_array{&m_network_list_mockup,
                        &m_password_mockup,
                        &m_connecting_mockup,
                        &m_success_mockup,
                        &m_failure_mockup},
     m_success_mockup  (/* in_is_success */ true)
{
}

bool PCStats::Device::Mockup::MockupBrowser::init()
{
    bool is_font_set_ready = false;

    is_font_set_ready = m_font_set.init();

    if (is_font_set_ready)
    {
        m_is_ready = m_renderer.init();
    }

    if (m_is_ready)
    {
        m_renderer.render(*m_screen_ptr_array[m_current_index]);
    }

    return m_is_ready;
}

void PCStats::Device::Mockup::MockupBrowser::tick()
{
    if (m_is_ready)
    {
        bool     is_from_panel           = false;
        bool     is_screenshot_requested = false;
        uint32_t requested_index         = 0;

        M5.update();

        if (M5.Touch.getDetail().wasReleased() )
        {
            m_current_index = (m_current_index + 1) % N_SCREENS;

            m_renderer.render(*m_screen_ptr_array[m_current_index]);
        }

        is_screenshot_requested = m_screenshot_sender.poll_request(&requested_index,
                                                                   &is_from_panel);

        if (is_screenshot_requested)
        {
            if (requested_index < N_SCREENS)
            {
                m_screenshot_sender.send(m_renderer,
                                         *m_screen_ptr_array[requested_index],
                                         is_from_panel);
            }
        }
    }
}
