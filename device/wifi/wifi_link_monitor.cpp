#include "wifi_link_monitor.h"

PCStats::Device::Wifi::WifiLinkMonitor::WifiLinkMonitor(IWifiRadio&          in_radio,
                                                        NetworkStateManager& in_network_state_manager)
    :m_connector            (in_radio),
     m_network_state_manager(in_network_state_manager),
     m_radio                (in_radio)
{
}

void PCStats::Device::Wifi::WifiLinkMonitor::poll_link(const uint32_t in_now_ms)
{
    WifiConnectionInfo info;

    const bool was_up = m_network_state_manager.is_connected();
    const bool is_up  = m_radio.poll_link(&info);

    m_network_state_manager.set_link(is_up,
                                     info);

    m_is_poll_urgent = false;
    m_poll_due_ms    = in_now_ms + POLL_INTERVAL_MS;

    if (was_up         &&
        is_up == false)
    {
        m_attempt_due_ms = in_now_ms + RECOVERY_TIME_MS;

        // The radio would otherwise keep trying by itself.
        if (m_is_recovery_allowed == false)
        {
            m_radio.disconnect();
        }
    }

    if (is_up                 == false &&
        m_is_recovery_allowed)
    {
        const bool is_due = m_is_attempt_urgent                                    ||
                            static_cast<int32_t>(in_now_ms - m_attempt_due_ms) >= 0;

        if (is_due)
        {
            m_is_attempt_urgent = false;

            m_connector.start(m_credentials);
        }
    }
}

void PCStats::Device::Wifi::WifiLinkMonitor::run_attempt(const uint32_t in_now_ms)
{
    const bool has_ended = m_connector.tick(in_now_ms);

    if (has_ended)
    {
        const bool is_restored = (m_connector.get_state() == WifiConnectionState::CONNECTED);

        if (is_restored)
        {
            m_network_state_manager.set_link(/* in_is_up */ true,
                                             m_connector.get_info() );
        }
        else
        {
            m_attempt_due_ms = in_now_ms + RECOVERY_TIME_MS;
        }
    }
}

void PCStats::Device::Wifi::WifiLinkMonitor::set_recovery_allowed(const bool in_is_allowed)
{
    const bool is_changed = (in_is_allowed != m_is_recovery_allowed);
    const bool is_lost    = m_is_watching                                  &&
                            m_network_state_manager.is_connected() == false;

    m_is_recovery_allowed = in_is_allowed;

    if (is_changed &&
        is_lost)
    {
        if (in_is_allowed)
        {
            m_is_attempt_urgent = true;
            m_is_poll_urgent    = true;
        }
        else
        {
            m_connector.cancel();
            m_radio.disconnect();
        }
    }
}

void PCStats::Device::Wifi::WifiLinkMonitor::start(const WifiCredentials& in_credentials)
{
    m_credentials       = in_credentials;
    m_is_attempt_urgent = false;
    m_is_poll_urgent    = true;
    m_is_watching       = true;
}

void PCStats::Device::Wifi::WifiLinkMonitor::stop()
{
    m_connector.cancel();

    m_is_watching = false;
}

bool PCStats::Device::Wifi::WifiLinkMonitor::tick(const uint32_t in_now_ms)
{
    const bool was_up = m_network_state_manager.is_connected();

    if (m_is_watching)
    {
        if (m_connector.get_state() == WifiConnectionState::CONNECTING)
        {
            run_attempt(in_now_ms);
        }
        else
        if (m_is_poll_urgent                                      ||
            static_cast<int32_t>(in_now_ms - m_poll_due_ms) >= 0)
        {
            poll_link(in_now_ms);
        }
    }

    return (m_network_state_manager.is_connected() != was_up);
}
