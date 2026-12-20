#include "application.h"

#include <M5Unified.h>

namespace PCStats::Device::App
{
    static uint32_t get_time_ms()
    {
        return ::millis();
    }
}

PCStats::Device::App::Application::Application()
    :m_host_data_manager           (&get_time_ms,
                                    Stats::UIViews::DashboardView::N_GRAPH_COLUMNS),
     m_host_connection_manager     (m_host_data_manager,
                                    &get_time_ms),
     m_connecting_controller       (m_radio,
                                    m_network_state_manager,
                                    m_credential_store,
                                    [this] { open_network_list(); },
                                    [this] { on_connection_ended(); }),
     m_connection_result_controller(m_network_state_manager,
                                    [this] { open_network_list(); },
                                    [this] { open_dashboard(); },
                                    [this](const Wifi::WifiCredentials& in_credentials) { open_password_window(in_credentials); },
                                    [this](const Wifi::WifiCredentials& in_credentials) { connect(in_credentials); }),
     m_dashboard_controller        (m_host_data_manager,
                                    m_network_state_manager,
                                    m_screen_state_manager,
                                    m_stats_settings,
                                    [this] { open_window(&m_connection_result_controller); }),
     m_link_monitor                (m_radio,
                                    m_network_state_manager),
     m_network_list_controller     (m_radio,
                                    m_network_state_manager,
                                    [this] { open_dashboard(); },
                                    [this](const Wifi::WifiNetwork& in_network) { on_network_chosen(in_network); }),
     m_password_controller         ([this] { open_network_list(); },
                                    [this](const Wifi::WifiNetwork& in_network, const std::string& in_password) { connect({in_network.name, in_password}); }),
     m_renderer                    (m_font_set),
     m_window_ptr_array            {&m_network_list_controller,
                                    &m_password_controller,
                                    &m_connecting_controller,
                                    &m_connection_result_controller,
                                    &m_dashboard_controller}
{
}

void PCStats::Device::App::Application::apply_sample_rate()
{
    const uint32_t rate_hz = m_stats_settings.get_sample_rate_hz();

    m_host_connection_manager.set_sample_rate(rate_hz);
}

void PCStats::Device::App::Application::connect(const Wifi::WifiCredentials& in_credentials)
{
    m_host_connection_manager.stop();
    m_link_monitor.stop           ();

    m_connecting_controller.open(in_credentials);
    open_window                 (&m_connecting_controller);
}

void PCStats::Device::App::Application::connect_remembered(const Wifi::WifiCredentials& in_credentials)
{
    m_connecting_controller.open_remembered(in_credentials);
    open_window                            (&m_connecting_controller);
}

uint32_t PCStats::Device::App::Application::get_open_window_index() const
{
    uint32_t result = 0;

    for (uint32_t n_window = 0; n_window < N_WINDOWS; n_window++)
    {
        if (m_window_ptr_array[n_window] == m_window_ptr)
        {
            result = n_window;
        }
    }

    return result;
}

void PCStats::Device::App::Application::handle_remote_command(const Debug::RemoteCommand& in_command)
{
    switch (in_command.type)
    {
        case Debug::RemoteCommandType::DROP_WIFI:
        {
            m_radio.disconnect();

            break;
        }

        case Debug::RemoteCommandType::QUERY_RENDER_TIME:
        {
            m_remote_control.send_render_time(m_last_render_us);

            break;
        }

        case Debug::RemoteCommandType::QUERY_SCREEN:
        {
            const uint32_t window_index = get_open_window_index();

            m_remote_control.send_screen_index(window_index);

            break;
        }

        case Debug::RemoteCommandType::READ_PANEL:
        {
            m_remote_control.send_panel(m_renderer);

            break;
        }

        case Debug::RemoteCommandType::SEND_FRAME:
        {
            if (in_command.screen_index < N_WINDOWS)
            {
                m_remote_control.send_frame(m_renderer,
                                            m_window_ptr_array[in_command.screen_index]->get_screen() );
            }

            break;
        }

        case Debug::RemoteCommandType::SHOW_SCREEN:
        {
            if (in_command.screen_index < N_WINDOWS)
            {
                open_window(m_window_ptr_array[in_command.screen_index]);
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
            ::abort();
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
        Wifi::WifiCredentials credentials;
        bool                  has_credentials = false;

        apply_sample_rate();

        has_credentials = m_credential_store.load(&credentials);

        if (has_credentials)
        {
            connect_remembered(credentials);
        }
        else
        {
            open_network_list();
        }

        update_display();
    }

    return m_is_ready;
}

bool PCStats::Device::App::Application::is_choosing_network() const
{
    return m_window_ptr == &m_network_list_controller ||
           m_window_ptr == &m_password_controller;
}

void PCStats::Device::App::Application::on_connection_ended()
{
    const bool is_connected = m_network_state_manager.is_connected();

    if (is_connected)
    {
        const Wifi::WifiConnectionOutcome& outcome = m_network_state_manager.get_last_outcome();

        m_link_monitor.start           (outcome.credentials);
        m_host_connection_manager.start({});
        open_dashboard                 ();
    }
    else
    {
        open_window(&m_connection_result_controller);
    }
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
        connect({in_network.name, ""});
    }
}

void PCStats::Device::App::Application::open_dashboard()
{
    open_window(&m_dashboard_controller);
}

void PCStats::Device::App::Application::open_network_list()
{
    open_window(&m_network_list_controller);
}

void PCStats::Device::App::Application::open_password_window(const Wifi::WifiCredentials& in_credentials)
{
    m_password_controller.open_with_password(in_credentials);
    open_window                             (&m_password_controller);
}

void PCStats::Device::App::Application::open_window(IWindowController* in_window_ptr)
{
    // Takes effect in update_display(), once the current touch has been handled.
    m_requested_window_ptr = in_window_ptr;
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

        watch_link();

        // PCs connect, grey out and are forgotten whichever window is open.
        m_host_connection_manager.tick();
        m_host_data_manager.refresh   ();

        // A command that opens a window takes effect before touches are read.
        if (m_requested_window_ptr == nullptr)
        {
            handle_touch      ();
            m_window_ptr->tick(::millis() );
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

        // Settled before the window is entered: the network list scans at once.
        m_link_monitor.set_recovery_allowed(is_choosing_network() == false);
        m_window_ptr->on_enter             ();
    }

    screen_ptr = &m_window_ptr->get_screen();
    start_us   = ::micros();

    if (screen_ptr != m_shown_screen_ptr)
    {
        screen_ptr->on_enter       ();
        screen_ptr->collect_changes(&m_dirty);
        m_renderer.render          (*screen_ptr);

        m_last_render_us   = ::micros() - start_us;
        m_shown_screen_ptr = screen_ptr;
    }
    else
    {
        screen_ptr->collect_changes(&m_dirty);

        if (m_dirty.is_empty() == false)
        {
            m_renderer.render_changes(*screen_ptr,
                                      m_dirty);

            m_last_render_us = ::micros() - start_us;
        }
    }

    m_dirty.clear();
}

void PCStats::Device::App::Application::watch_link()
{
    const bool has_changed  = m_link_monitor.tick(::millis() );
    const bool is_connected = m_network_state_manager.is_connected();

    // The listeners are opened afresh on a link that is back, possibly with another address.
    if (has_changed &&
        is_connected)
    {
        m_host_connection_manager.stop ();
        m_host_connection_manager.start({});
    }
}
