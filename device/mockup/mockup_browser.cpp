#include "mockup_browser.h"

#include <M5Unified.h>

PCStats::Device::Mockup::MockupBrowser::MockupBrowser()
    :m_connecting_mockup  ([this] { request_screen(MockupScreen::NETWORK_LIST); }),
     m_failure_mockup     (/* in_is_success */ false,
                           [this] { request_screen(MockupScreen::NETWORK_LIST); },
                           [this] { request_screen(MockupScreen::CONNECTING);   }),
     m_network_list_mockup([this] { request_screen(MockupScreen::PASSWORD); }),
     m_password_mockup    ([this] { request_screen(MockupScreen::NETWORK_LIST); },
                           [this] { request_screen(MockupScreen::CONNECTING);   }),
     m_renderer           (m_font_set),
     m_screen_ptr_array   {&m_network_list_mockup,
                           &m_password_mockup,
                           &m_connecting_mockup,
                           &m_success_mockup,
                           &m_failure_mockup},
     m_success_mockup     (/* in_is_success */ true,
                           [this] { request_screen(MockupScreen::NETWORK_LIST); },
                           [] {})
{
}

void PCStats::Device::Mockup::MockupBrowser::advance_connecting()
{
    constexpr uint32_t CONNECTING_DURATION_MS = 3000;

    if (m_current_screen                   == MockupScreen::CONNECTING &&
        m_has_screen_request               == false                    &&
        millis() - m_connecting_start_ms   >= CONNECTING_DURATION_MS)
    {
        const MockupScreen result_screen = m_is_next_success ? MockupScreen::SUCCESS
                                                             : MockupScreen::FAILURE;

        // Alternate, so that both results can be reached.
        m_is_next_success = (m_is_next_success == false);

        request_screen(result_screen);
    }
}

void PCStats::Device::Mockup::MockupBrowser::handle_remote_command(const Debug::RemoteCommand& in_command)
{
    switch (in_command.type)
    {
        case Debug::RemoteCommandType::QUERY_SCREEN:
        {
            m_remote_control.send_screen_index(static_cast<uint32_t>(m_current_screen) );

            break;
        }

        case Debug::RemoteCommandType::READ_PANEL:
        {
            m_remote_control.send_panel(m_renderer);

            break;
        }

        case Debug::RemoteCommandType::SEND_FRAME:
        {
            if (in_command.screen_index < N_SCREENS)
            {
                m_remote_control.send_frame(m_renderer,
                                            *m_screen_ptr_array[in_command.screen_index]);
            }

            break;
        }

        case Debug::RemoteCommandType::SHOW_SCREEN:
        {
            if (in_command.screen_index < N_SCREENS)
            {
                request_screen(static_cast<MockupScreen>(in_command.screen_index) );
            }

            break;
        }

        case Debug::RemoteCommandType::TOUCH_DOWN:
        {
            m_is_remote_touched = true;
            m_remote_position   = in_command.position;

            break;
        }

        case Debug::RemoteCommandType::TOUCH_UP:
        {
            m_is_remote_touched = false;

            break;
        }

        default:
        {
            abort();
        }
    }
}

void PCStats::Device::Mockup::MockupBrowser::handle_touch()
{
    const auto           detail     = M5.Touch.getDetail();
    UI::Core::TouchEvent event;
    bool                 has_event  = false;
    bool                 is_touched = m_is_remote_touched;
    UI::Core::Point      position   = m_remote_position;

    if (m_is_remote_touched == false)
    {
        is_touched = detail.isPressed();
        position.x = detail.x;
        position.y = detail.y;
    }

    has_event = m_touch_recognizer.update(is_touched,
                                          position,
                                          &event);

    if (has_event)
    {
        m_screen_ptr_array[static_cast<uint32_t>(m_current_screen)]->on_touch(event,
                                                                              &m_dirty);
    }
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
        request_screen       (MockupScreen::NETWORK_LIST);
        show_requested_screen();
    }

    return m_is_ready;
}

void PCStats::Device::Mockup::MockupBrowser::request_screen(const MockupScreen in_screen)
{
    m_has_screen_request = true;
    m_requested_screen   = in_screen;
}

void PCStats::Device::Mockup::MockupBrowser::show_requested_screen()
{
    UI::Screens::IScreen* screen_ptr = m_screen_ptr_array[static_cast<uint32_t>(m_requested_screen)];

    m_connecting_start_ms = millis();
    m_current_screen      = m_requested_screen;
    m_has_screen_request  = false;

    screen_ptr->on_enter();
    m_renderer.render   (*screen_ptr);
}

void PCStats::Device::Mockup::MockupBrowser::tick()
{
    if (m_is_ready)
    {
        Debug::RemoteCommand command;
        bool                 has_command = false;

        M5.update();

        has_command = m_remote_control.poll_command(&command);

        if (has_command)
        {
            handle_remote_command(command);
        }

        handle_touch      ();
        advance_connecting();

        if (m_has_screen_request)
        {
            show_requested_screen();
        }
        else
        if (m_dirty.is_empty() == false)
        {
            m_renderer.render_changes(*m_screen_ptr_array[static_cast<uint32_t>(m_current_screen)],
                                      m_dirty);
        }

        m_dirty.clear();
    }
}
