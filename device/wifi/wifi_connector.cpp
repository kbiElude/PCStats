#include "wifi_connector.h"

#include <cstdlib>

namespace PCStats::Device::Wifi
{
    static constexpr uint32_t N_MAX_ATTEMPTS = 3;
}

PCStats::Device::Wifi::WifiConnector::WifiConnector(IWifiRadio& in_radio)
    :m_radio(in_radio)
{
}

void PCStats::Device::Wifi::WifiConnector::cancel()
{
    if (m_state == WifiConnectionState::CONNECTING)
    {
        m_radio.disconnect();

        m_state = WifiConnectionState::IDLE;
    }
}

void PCStats::Device::Wifi::WifiConnector::finish_with_failure()
{
    m_radio.disconnect();

    m_state = WifiConnectionState::FAILED;
}

const PCStats::Device::Wifi::WifiCredentials& PCStats::Device::Wifi::WifiConnector::get_credentials() const
{
    return m_credentials;
}

uint32_t PCStats::Device::Wifi::WifiConnector::get_elapsed_ms() const
{
    return m_elapsed_ms;
}

const PCStats::Device::Wifi::WifiConnectionInfo& PCStats::Device::Wifi::WifiConnector::get_info() const
{
    return m_info;
}

PCStats::Device::Wifi::WifiConnectionState PCStats::Device::Wifi::WifiConnector::get_state() const
{
    return m_state;
}

void PCStats::Device::Wifi::WifiConnector::poll_attempt(const uint32_t in_now_ms)
{
    WifiConnectionInfo        info;
    const WifiConnectionState attempt_state = m_radio.poll_connection(&info);

    switch (attempt_state)
    {
        case WifiConnectionState::CONNECTED:
        {
            m_info  = info;
            m_state = WifiConnectionState::CONNECTED;

            break;
        }

        case WifiConnectionState::CONNECTING:
        {
            break;
        }

        case WifiConnectionState::FAILED:
        {
            record_failure(info.failure_reason,
                           in_now_ms);

            break;
        }

        case WifiConnectionState::IDLE:
        default:
        {
            // A started attempt is never idle.
            ::abort();
        }
    }
}

void PCStats::Device::Wifi::WifiConnector::record_failure(const Wifi::WifiFailureReason in_reason,
                                                          const uint32_t                in_now_ms)
{
    constexpr uint32_t RETRY_DELAY_MS = 500;

    // A reason that says something is not replaced by one that does not.
    const bool is_informative = in_reason             != WifiFailureReason::OTHER   ||
                                m_info.failure_reason == WifiFailureReason::TIMEOUT;

    if (is_informative)
    {
        m_info.failure_reason = in_reason;
    }

    if (m_n_attempts < N_MAX_ATTEMPTS)
    {
        // At once, so that its late events pass during the delay instead of counting against the next attempt.
        m_radio.disconnect();

        m_attempt_due_ms     = in_now_ms + RETRY_DELAY_MS;
        m_is_attempt_pending = true;
    }
    else
    {
        finish_with_failure();
    }
}

void PCStats::Device::Wifi::WifiConnector::start(const WifiCredentials& in_credentials)
{
    m_credentials         = in_credentials;
    m_elapsed_ms          = 0;
    m_info                = WifiConnectionInfo();
    m_info.failure_reason = WifiFailureReason::TIMEOUT;
    m_is_attempt_pending  = true;
    m_is_clock_started    = false;
    m_n_attempts          = 0;
    m_state               = WifiConnectionState::CONNECTING;
}

void PCStats::Device::Wifi::WifiConnector::start_attempt(const uint32_t in_now_ms)
{
    const bool is_started = m_radio.connect(m_credentials);

    m_is_attempt_pending = false;
    m_n_attempts++;

    if (is_started == false)
    {
        record_failure(WifiFailureReason::OTHER,
                       in_now_ms);
    }
}

bool PCStats::Device::Wifi::WifiConnector::tick(const uint32_t in_now_ms)
{
    const WifiConnectionState state_before = m_state;

    if (m_state == WifiConnectionState::CONNECTING)
    {
        if (m_is_clock_started == false)
        {
            m_attempt_due_ms   = in_now_ms;
            m_is_clock_started = true;
            m_start_ms         = in_now_ms;
        }

        m_elapsed_ms = in_now_ms - m_start_ms;

        if (m_elapsed_ms >= TIME_LIMIT_MS)
        {
            m_elapsed_ms = TIME_LIMIT_MS;

            finish_with_failure();
        }
        else
        if (m_is_attempt_pending == false)
        {
            poll_attempt(in_now_ms);
        }
        else
        if (static_cast<int32_t>(in_now_ms - m_attempt_due_ms) >= 0)
        {
            start_attempt(in_now_ms);
        }
    }

    return (m_state != state_before);
}
