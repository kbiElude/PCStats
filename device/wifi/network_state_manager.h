#pragma once

#include "types.h"

namespace PCStats::Device::Wifi
{
    // What is known about the network link: whether it is up, and how the last connection ended. For the UI thread.
    class NetworkStateManager
    {
    public:
        const WifiConnectionOutcome& get_last_outcome() const;
        bool                         is_connected    () const;
        // A new connection is being made, so any previous one is gone.
        void set_connecting();
        void set_outcome   (const WifiConnectionOutcome& in_outcome);

    private:
        bool                  m_is_connected = false;
        WifiConnectionOutcome m_last_outcome;
    };
}
