#include "network_state_manager.h"

const PCStats::Device::Wifi::WifiConnectionOutcome& PCStats::Device::Wifi::NetworkStateManager::get_last_outcome() const
{
    return m_last_outcome;
}

const PCStats::Device::Wifi::WifiConnectionInfo& PCStats::Device::Wifi::NetworkStateManager::get_link_info() const
{
    return m_link_info;
}

bool PCStats::Device::Wifi::NetworkStateManager::has_network() const
{
    return m_has_network;
}

bool PCStats::Device::Wifi::NetworkStateManager::is_connected() const
{
    return m_is_connected;
}

void PCStats::Device::Wifi::NetworkStateManager::set_connecting()
{
    m_has_network  = false;
    m_is_connected = false;
}

void PCStats::Device::Wifi::NetworkStateManager::set_link(const bool                in_is_up,
                                                          const WifiConnectionInfo& in_info)
{
    m_is_connected = in_is_up;

    if (in_is_up)
    {
        m_link_info = in_info;
    }
}

void PCStats::Device::Wifi::NetworkStateManager::set_outcome(const WifiConnectionOutcome& in_outcome)
{
    m_has_network  = in_outcome.is_connected;
    m_is_connected = in_outcome.is_connected;
    m_last_outcome = in_outcome;
    m_link_info    = in_outcome.info;
}
