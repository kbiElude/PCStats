#pragma once

#include "types.h"

namespace PCStats::Device::Wifi
{
    class IWifiRadio
    {
    public:
        virtual ~IWifiRadio() = default;

        // The state of the started scan; the networks, as heard, are filled in once it has succeeded.
        virtual WifiScanState poll_scan (WifiNetworkVec* out_network_vec_ptr) = 0;
        // Does not wait for the scan.
        virtual bool          start_scan()                                    = 0;
    };
}
