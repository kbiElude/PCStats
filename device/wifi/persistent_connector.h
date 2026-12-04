#pragma once

#include <cstdint>

#include "i_wifi_radio.h"
#include "types.h"
#include "wifi_connector.h"

namespace PCStats::Device::Wifi
{
    // Connects like WifiConnector, but may start over after a failed round, with a pause in between.
    class PersistentConnector
    {
    public:
        // Rounds follow one another until the connection succeeds or is cancelled.
        static constexpr uint32_t N_UNLIMITED_ROUNDS = UINT32_MAX;

        explicit PersistentConnector(IWifiRadio& in_radio);

        // Abandons a running connection, also during a pause.
        void                   cancel         ();
        const WifiCredentials& get_credentials() const;
        // Of the current round.
        uint32_t                  get_elapsed_ms() const;
        const WifiConnectionInfo& get_info      () const;
        // CONNECTING throughout the rounds and the pauses.
        WifiConnectionState get_state() const;
        // The first attempt is made by the next tick.
        void start(const WifiCredentials& in_credentials,
                   const uint32_t         in_n_extra_rounds);
        // True if the state has changed.
        bool tick(const uint32_t in_now_ms);

    private:
        WifiConnector       m_connector;
        // Between two rounds.
        bool                m_is_pausing     = false;
        uint32_t            m_n_extra_rounds = 0;
        uint32_t            m_round_due_ms   = 0;
        WifiConnectionState m_state          = WifiConnectionState::IDLE;
    };
}
