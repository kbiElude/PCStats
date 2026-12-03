#pragma once

#include <cstdint>

#include "i_wifi_radio.h"
#include "types.h"

namespace PCStats::Device::Wifi
{
    // Connects to one network without blocking: a few attempts within a time limit.
    class WifiConnector
    {
    public:
        static constexpr uint32_t TIME_LIMIT_MS = 15000;

        explicit WifiConnector(IWifiRadio& in_radio);

        // Abandons a running connection.
        void                      cancel         ();
        const WifiCredentials&    get_credentials() const;
        uint32_t                  get_elapsed_ms () const;
        const WifiConnectionInfo& get_info       () const;
        WifiConnectionState       get_state      () const;
        // The first attempt is made by the next tick.
        void start(const WifiCredentials& in_credentials);
        // True if the state has changed.
        bool tick(const uint32_t in_now_ms);

    private:
        void finish_with_failure();
        void poll_attempt       (const uint32_t                in_now_ms);
        void record_failure     (const Wifi::WifiFailureReason in_reason,
                                 const uint32_t                in_now_ms);
        void start_attempt      (const uint32_t                in_now_ms);

        uint32_t            m_attempt_due_ms     = 0;
        WifiCredentials     m_credentials;
        uint32_t            m_elapsed_ms         = 0;
        WifiConnectionInfo  m_info;
        bool                m_is_attempt_pending = false;
        bool                m_is_clock_started   = false;
        uint32_t            m_n_attempts         = 0;
        IWifiRadio&         m_radio;
        uint32_t            m_start_ms           = 0;
        WifiConnectionState m_state              = WifiConnectionState::IDLE;
    };
}
