#include "network_state_manager.h"

const PCStats::Device::Wifi::WifiConnectionOutcome& PCStats::Device::Wifi::NetworkStateManager::get_last_outcome() const
{
    return m_last_outcome;
}

bool PCStats::Device::Wifi::NetworkStateManager::is_connected() const
{
    return m_is_connected;
}

void PCStats::Device::Wifi::NetworkStateManager::set_connecting()
{
    m_is_connected = false;
}

void PCStats::Device::Wifi::NetworkStateManager::set_outcome(const WifiConnectionOutcome& in_outcome)
{
    m_is_connected = in_outcome.is_connected;
    m_last_outcome = in_outcome;
}
