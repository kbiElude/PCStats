#include "connection_result_controller.h"

PCStats::Device::Wifi::UIControllers::ConnectionResultController::ConnectionResultController(const Wifi::NetworkStateManager& in_network_state_manager,
                                                                                             const UI::Widgets::ActionFunc&   in_on_change_network_func,
                                                                                             const UI::Widgets::ActionFunc&   in_on_done_func,
                                                                                             const CredentialsFunc&           in_on_edit_password_func,
                                                                                             const CredentialsFunc&           in_on_retry_func)
    :m_network_state_manager (in_network_state_manager),
     m_on_change_network_func(in_on_change_network_func),
     m_on_done_func          (in_on_done_func),
     m_on_edit_password_func (in_on_edit_password_func),
     m_on_retry_func         (in_on_retry_func),
     m_view                  (*this)
{
}

PCStats::Device::UI::Screens::IScreen& PCStats::Device::Wifi::UIControllers::ConnectionResultController::get_screen()
{
    return m_view;
}

bool PCStats::Device::Wifi::UIControllers::ConnectionResultController::is_link_changed() const
{
    const Wifi::WifiConnectionInfo& info  = m_network_state_manager.get_link_info();
    const bool                      is_up = m_network_state_manager.is_connected();

    return is_up           != m_shown_is_up           ||
           info.ip_address != m_shown_info.ip_address ||
           info.rssi_dbm   != m_shown_info.rssi_dbm;
}

bool PCStats::Device::Wifi::UIControllers::ConnectionResultController::offers_password_edit() const
{
    const Wifi::WifiConnectionOutcome& outcome      = m_network_state_manager.get_last_outcome();
    const bool                         has_password = (outcome.credentials.password.empty() == false);

    return outcome.info.failure_reason == Wifi::WifiFailureReason::AUTHENTICATION &&
           has_password;
}

void PCStats::Device::Wifi::UIControllers::ConnectionResultController::on_change_network_requested()
{
    m_on_change_network_func();
}

void PCStats::Device::Wifi::UIControllers::ConnectionResultController::on_done_requested()
{
    m_on_done_func();
}

void PCStats::Device::Wifi::UIControllers::ConnectionResultController::on_enter()
{
    const bool has_network = m_network_state_manager.has_network();

    if (has_network)
    {
        show_link();
    }
    else
    {
        const Wifi::WifiConnectionOutcome& outcome     = m_network_state_manager.get_last_outcome();
        const bool                         offers_edit = offers_password_edit();

        m_view.show_failure(outcome.credentials.name,
                            outcome.info.failure_reason,
                            offers_edit);
    }
}

void PCStats::Device::Wifi::UIControllers::ConnectionResultController::on_remedy_requested()
{
    const bool                         offers_edit = offers_password_edit();
    const Wifi::WifiConnectionOutcome& outcome     = m_network_state_manager.get_last_outcome();

    if (offers_edit)
    {
        m_on_edit_password_func(outcome.credentials);
    }
    else
    {
        m_on_retry_func(outcome.credentials);
    }
}

void PCStats::Device::Wifi::UIControllers::ConnectionResultController::show_link()
{
    const Wifi::WifiConnectionOutcome& outcome = m_network_state_manager.get_last_outcome();

    m_shown_info  = m_network_state_manager.get_link_info();
    m_shown_is_up = m_network_state_manager.is_connected();

    if (m_shown_is_up)
    {
        m_view.show_success(outcome.credentials.name,
                            m_shown_info.ip_address,
                            m_shown_info.rssi_dbm);
    }
    else
    {
        m_view.show_link_lost(outcome.credentials.name);
    }
}

void PCStats::Device::Wifi::UIControllers::ConnectionResultController::tick(const uint32_t)
{
    const bool has_network = m_network_state_manager.has_network();

    if (has_network)
    {
        const bool is_changed = is_link_changed();

        if (is_changed)
        {
            show_link();
        }
    }
}
