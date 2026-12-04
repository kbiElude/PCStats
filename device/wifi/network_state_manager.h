#pragma once

#include "types.h"

namespace PCStats::Device::Wifi
{
    // What is known about the network link: how the last connection ended, and whether the link is up now. For the UI
    // thread.
    class NetworkStateManager
    {
    public:
        const WifiConnectionOutcome& get_last_outcome() const;
        // Address and signal, as last seen while the link was up.
        const WifiConnectionInfo& get_link_info() const;
        // A connection has been established and not given up since, whether or not its link is up now.
        bool has_network () const;
        bool is_connected() const;
        // A new connection is being made, so any previous one is gone.
        void set_connecting();
        void set_link      (const bool                   in_is_up,
                            const WifiConnectionInfo&    in_info);
        void set_outcome   (const WifiConnectionOutcome& in_outcome);

    private:
        bool                  m_has_network  = false;
        bool                  m_is_connected = false;
        WifiConnectionOutcome m_last_outcome;
        WifiConnectionInfo    m_link_info;
    };
}
