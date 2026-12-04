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
    const Wifi::WifiConnectionOutcome& outcome = m_network_state_manager.get_last_outcome();

    if (outcome.is_connected)
    {
        m_view.show_success(outcome.credentials.name,
                            outcome.info.ip_address,
                            outcome.info.rssi_dbm);
    }
    else
    {
        const bool offers_edit = offers_password_edit();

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

void PCStats::Device::Wifi::UIControllers::ConnectionResultController::tick(const uint32_t)
{
}
