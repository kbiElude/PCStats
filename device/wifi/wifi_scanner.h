#pragma once

#include "i_wifi_radio.h"
#include "types.h"

namespace PCStats::Device::Wifi
{
    // Scans without blocking and lists each network name once, strongest first.
    class WifiScanner
    {
    public:
        explicit WifiScanner(IWifiRadio& in_radio);

        const WifiNetworkVec& get_networks() const;
        WifiScanState         get_state   () const;
        // Does nothing while a scan is running.
        void start();
        // True if the state has changed.
        bool tick();

    private:
        // Leaves out hidden networks.
        static WifiNetworkVec merge_and_sort(const WifiNetworkVec& in_heard_vec);

        WifiNetworkVec m_network_vec;
        IWifiRadio&    m_radio;
        WifiScanState  m_state       = WifiScanState::IDLE;
    };
}
