#include "connecting_controller.h"

PCStats::Device::Wifi::UIControllers::ConnectingController::ConnectingController(Wifi::IWifiRadio&              in_radio,
                                                                                 Wifi::IWifiCredentialStore&    in_store,
                                                                                 const UI::Widgets::ActionFunc& in_on_cancel_func,
                                                                                 const ConnectionEndedFunc&     in_on_ended_func)
    :m_connector     (in_radio),
     m_on_cancel_func(in_on_cancel_func),
     m_on_ended_func (in_on_ended_func),
     m_store         (in_store),
     m_view          (*this)
{
}

PCStats::Device::UI::Screens::IScreen& PCStats::Device::Wifi::UIControllers::ConnectingController::get_screen()
{
    return m_view;
}

void PCStats::Device::Wifi::UIControllers::ConnectingController::on_cancel_requested()
{
    m_connector.cancel();
    m_on_cancel_func  ();
}

void PCStats::Device::Wifi::UIControllers::ConnectingController::on_enter()
{
    m_connector.start       (m_credentials);
    m_view.show_network_name(m_credentials.name);
    show_progress           ();
}

void PCStats::Device::Wifi::UIControllers::ConnectingController::open(const Wifi::WifiCredentials& in_credentials)
{
    m_credentials = in_credentials;
}

void PCStats::Device::Wifi::UIControllers::ConnectingController::report_outcome()
{
    Wifi::WifiConnectionOutcome outcome;

    outcome.credentials  = m_connector.get_credentials();
    outcome.info         = m_connector.get_info();
    outcome.is_connected = (m_connector.get_state() == Wifi::WifiConnectionState::CONNECTED);

    // Only a network that worked is worth remembering.
    if (outcome.is_connected)
    {
        m_store.save(outcome.credentials);
    }

    m_on_ended_func(outcome);
}

void PCStats::Device::Wifi::UIControllers::ConnectingController::show_progress()
{
    const uint32_t elapsed_ms = m_connector.get_elapsed_ms();

    m_view.show_progress(elapsed_ms,
                         Wifi::WifiConnector::TIME_LIMIT_MS);
}

void PCStats::Device::Wifi::UIControllers::ConnectingController::tick(const uint32_t in_now_ms)
{
    const bool has_changed = m_connector.tick(in_now_ms);

    show_progress();

    // A running connection changes state once: when it ends.
    if (has_changed)
    {
        report_outcome();
    }
}
