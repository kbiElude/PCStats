#include "persistent_connector.h"

namespace PCStats::Device::Wifi
{
    // Long enough for the radio to settle between rounds.
    static constexpr uint32_t ROUND_PAUSE_MS = 2000;
}

PCStats::Device::Wifi::PersistentConnector::PersistentConnector(IWifiRadio& in_radio)
    :m_connector(in_radio)
{
}

void PCStats::Device::Wifi::PersistentConnector::cancel()
{
    if (m_state == WifiConnectionState::CONNECTING)
    {
        m_connector.cancel();

        m_is_pausing = false;
        m_state      = WifiConnectionState::IDLE;
    }
}

const PCStats::Device::Wifi::WifiCredentials& PCStats::Device::Wifi::PersistentConnector::get_credentials() const
{
    return m_connector.get_credentials();
}

uint32_t PCStats::Device::Wifi::PersistentConnector::get_elapsed_ms() const
{
    return m_connector.get_elapsed_ms();
}

const PCStats::Device::Wifi::WifiConnectionInfo& PCStats::Device::Wifi::PersistentConnector::get_info() const
{
    return m_connector.get_info();
}

PCStats::Device::Wifi::WifiConnectionState PCStats::Device::Wifi::PersistentConnector::get_state() const
{
    return m_state;
}

void PCStats::Device::Wifi::PersistentConnector::start(const WifiCredentials& in_credentials,
                                                       const uint32_t         in_n_extra_rounds)
{
    m_connector.start(in_credentials);

    m_is_pausing     = false;
    m_n_extra_rounds = in_n_extra_rounds;
    m_state          = WifiConnectionState::CONNECTING;
}

bool PCStats::Device::Wifi::PersistentConnector::tick(const uint32_t in_now_ms)
{
    const WifiConnectionState state_before = m_state;

    if (m_state == WifiConnectionState::CONNECTING)
    {
        if (m_is_pausing)
        {
            if (static_cast<int32_t>(in_now_ms - m_round_due_ms) >= 0)
            {
                const WifiCredentials credentials = m_connector.get_credentials();

                m_is_pausing = false;

                m_connector.start(credentials);
            }
        }
        else
        {
            const bool has_round_ended = m_connector.tick(in_now_ms);

            if (has_round_ended)
            {
                const WifiConnectionState round_state = m_connector.get_state();

                const bool is_retried = round_state      == WifiConnectionState::FAILED &&
                                        m_n_extra_rounds >  0;

                if (is_retried)
                {
                    m_is_pausing   = true;
                    m_round_due_ms = in_now_ms + ROUND_PAUSE_MS;

                    if (m_n_extra_rounds != N_UNLIMITED_ROUNDS)
                    {
                        m_n_extra_rounds--;
                    }
                }
                else
                {
                    m_state = round_state;
                }
            }
        }
    }

    return (m_state != state_before);
}
