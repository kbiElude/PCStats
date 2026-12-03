#include "application.h"

#include <M5Unified.h>

namespace PCStats::Device::App
{
    // Remote screen indices: the network list, the password window, then the mockups.
    static constexpr uint32_t NETWORK_LIST_SCREEN_INDEX = 0;
    static constexpr uint32_t PASSWORD_SCREEN_INDEX     = 1;
    static constexpr uint32_t FIRST_MOCKUP_SCREEN_INDEX = 2;
}

PCStats::Device::App::Application::Application()
    :m_mockup_browser         ([this] { open_window(&m_network_list_controller); }),
     m_network_list_controller(m_radio,
                               [this](const Wifi::WifiNetwork& in_network) { on_network_chosen(in_network); }),
     m_password_controller    ([this] { open_window(&m_network_list_controller); },
                               // Joining is not implemented: the connecting mockup stands in.
                               [this](const Wifi::WifiNetwork&, const std::string&) { open_mockup(Mockup::MockupScreen::CONNECTING); }),
     m_renderer               (m_font_set)
{
}

uint32_t PCStats::Device::App::Application::get_open_screen_index() const
{
    uint32_t result = NETWORK_LIST_SCREEN_INDEX;

    if (m_window_ptr == &m_password_controller)
    {
        result = PASSWORD_SCREEN_INDEX;
    }
    else
    if (m_window_ptr == &m_mockup_browser)
    {
        result = FIRST_MOCKUP_SCREEN_INDEX + static_cast<uint32_t>(m_mockup_browser.get_shown_screen() );
    }

    return result;
}

void PCStats::Device::App::Application::handle_remote_command(const Debug::RemoteCommand& in_command)
{
    const uint32_t n_screens = FIRST_MOCKUP_SCREEN_INDEX + Mockup::MockupBrowser::N_SCREENS;

    switch (in_command.type)
    {
        case Debug::RemoteCommandType::QUERY_RENDER_TIME:
        {
            m_remote_control.send_render_time(m_last_render_us);

            break;
        }

        case Debug::RemoteCommandType::QUERY_SCREEN:
        {
            const uint32_t screen_index = get_open_screen_index();

            m_remote_control.send_screen_index(screen_index);

            break;
        }

        case Debug::RemoteCommandType::READ_PANEL:
        {
            m_remote_control.send_panel(m_renderer);

            break;
        }

        case Debug::RemoteCommandType::SEND_FRAME:
        {
            if (in_command.screen_index < n_screens)
            {
                send_remote_frame(in_command.screen_index);
            }

            break;
        }

        case Debug::RemoteCommandType::SHOW_SCREEN:
        {
            if (in_command.screen_index < n_screens)
            {
                show_remote_screen(in_command.screen_index);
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

void PCStats::Device::App::Application::handle_touch()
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
        m_window_ptr->get_screen().on_touch(event,
                                            &m_dirty);
    }
}

bool PCStats::Device::App::Application::init()
{
    bool is_font_set_ready = false;

    is_font_set_ready = m_font_set.init();

    if (is_font_set_ready)
    {
        m_is_ready = m_renderer.init();
    }

    if (m_is_ready)
    {
        open_window   (&m_network_list_controller);
        update_display();
    }

    return m_is_ready;
}

void PCStats::Device::App::Application::on_network_chosen(const Wifi::WifiNetwork& in_network)
{
    if (in_network.is_secured)
    {
        m_password_controller.open(in_network);
        open_window               (&m_password_controller);
    }
    else
    {
        open_mockup(Mockup::MockupScreen::CONNECTING);
    }
}

void PCStats::Device::App::Application::open_mockup(const Mockup::MockupScreen in_screen)
{
    m_mockup_browser.show(in_screen);
    open_window          (&m_mockup_browser);
}

void PCStats::Device::App::Application::open_window(IWindowController* in_window_ptr)
{
    // Takes effect in update_display(), once the current touch has been handled.
    m_requested_window_ptr = in_window_ptr;
}

void PCStats::Device::App::Application::send_remote_frame(const uint32_t in_screen_index)
{
    UI::Screens::IScreen* screen_ptr = &m_network_list_controller.get_screen();

    if (in_screen_index == PASSWORD_SCREEN_INDEX)
    {
        screen_ptr = &m_password_controller.get_screen();
    }
    else
    if (in_screen_index >= FIRST_MOCKUP_SCREEN_INDEX)
    {
        const Mockup::MockupScreen mockup_screen = static_cast<Mockup::MockupScreen>(in_screen_index - FIRST_MOCKUP_SCREEN_INDEX);

        screen_ptr = &m_mockup_browser.get_screen(mockup_screen);
    }

    m_remote_control.send_frame(m_renderer,
                                *screen_ptr);
}

void PCStats::Device::App::Application::show_remote_screen(const uint32_t in_screen_index)
{
    if (in_screen_index == NETWORK_LIST_SCREEN_INDEX)
    {
        open_window(&m_network_list_controller);
    }
    else
    if (in_screen_index == PASSWORD_SCREEN_INDEX)
    {
        open_window(&m_password_controller);
    }
    else
    {
        const Mockup::MockupScreen mockup_screen = static_cast<Mockup::MockupScreen>(in_screen_index - FIRST_MOCKUP_SCREEN_INDEX);

        open_mockup(mockup_screen);
    }
}

void PCStats::Device::App::Application::tick()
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

        // A command that opens a window takes effect before touches are read.
        if (m_requested_window_ptr == nullptr)
        {
            handle_touch      ();
            m_window_ptr->tick(millis() );
        }

        update_display();
    }
}

void PCStats::Device::App::Application::update_display()
{
    UI::Screens::IScreen* screen_ptr = nullptr;
    uint32_t              start_us   = 0;

    if (m_requested_window_ptr != nullptr)
    {
        m_window_ptr           = m_requested_window_ptr;
        m_requested_window_ptr = nullptr;
        m_shown_screen_ptr     = nullptr;

        m_window_ptr->on_enter();
    }

    screen_ptr = &m_window_ptr->get_screen();
    start_us   = micros();

    if (screen_ptr != m_shown_screen_ptr)
    {
        screen_ptr->on_enter       ();
        screen_ptr->collect_changes(&m_dirty);
        m_renderer.render          (*screen_ptr);

        m_last_render_us   = micros() - start_us;
        m_shown_screen_ptr = screen_ptr;
    }
    else
    {
        screen_ptr->collect_changes(&m_dirty);

        if (m_dirty.is_empty() == false)
        {
            m_renderer.render_changes(*screen_ptr,
                                      m_dirty);

            m_last_render_us = micros() - start_us;
        }
    }

    m_dirty.clear();
}
