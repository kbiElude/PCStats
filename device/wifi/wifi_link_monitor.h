#pragma once

#include <cstdint>

#include "i_wifi_radio.h"
#include "network_state_manager.h"
#include "types.h"
#include "wifi_connector.h"

namespace PCStats::Device::Wifi
{
    // Watches an established link, records its state and restores it if the radio does not do so by itself.
    class WifiLinkMonitor
    {
    public:
        static constexpr uint32_t POLL_INTERVAL_MS = 500;
        // What the radio has to restore a lost link, and the pause between two attempts of the monitor.
        static constexpr uint32_t RECOVERY_TIME_MS = 15000;

        WifiLinkMonitor(IWifiRadio&          in_radio,
                        NetworkStateManager& in_network_state_manager);

        // While not allowed, the radio is left alone, as a scan needs it to be. Once allowed again, a lost link is
        // tried at once.
        void set_recovery_allowed(const bool in_is_allowed);
        // Watches the link just established with these credentials.
        void start(const WifiCredentials& in_credentials);
        // Gives the link up, along with any attempt to restore it.
        void stop();
        // True if the link has been lost or restored.
        bool tick(const uint32_t in_now_ms);

    private:
        void poll_link  (const uint32_t in_now_ms);
        void run_attempt(const uint32_t in_now_ms);

        uint32_t             m_attempt_due_ms      = 0;
        WifiConnector        m_connector;
        WifiCredentials      m_credentials;
        bool                 m_is_attempt_urgent   = false;
        bool                 m_is_poll_urgent      = false;
        bool                 m_is_recovery_allowed = true;
        bool                 m_is_watching         = false;
        NetworkStateManager& m_network_state_manager;
        uint32_t             m_poll_due_ms         = 0;
        IWifiRadio&          m_radio;
    };
}
