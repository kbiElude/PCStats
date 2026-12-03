#pragma once

#include "i_wifi_radio.h"

namespace PCStats::Device::Wifi
{
    class Esp32WifiRadio : public IWifiRadio
    {
    public:
        WifiScanState poll_scan (WifiNetworkVec* out_network_vec_ptr) override;
        bool          start_scan()                                    override;
    };
}
