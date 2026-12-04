#pragma once

#include "types.h"

namespace PCStats::Device::Wifi
{
    class IWifiRadio
    {
    public:
        virtual ~IWifiRadio() = default;

        // Starts one connection attempt, dropping any connection; does not wait for it.
        virtual bool connect(const WifiCredentials& in_credentials) = 0;
        // Also abandons an attempt.
        virtual void disconnect() = 0;
        // CONNECTING until the attempt succeeds or fails; the info is filled in for either.
        virtual WifiConnectionState poll_connection(WifiConnectionInfo* out_info_ptr) = 0;
        // True while an established link is up; address and signal are filled in then.
        virtual bool poll_link(WifiConnectionInfo* out_info_ptr) = 0;
        // The state of the started scan; the networks, as heard, are filled in once it has succeeded.
        virtual WifiScanState poll_scan(WifiNetworkVec* out_network_vec_ptr) = 0;
        // Does not wait for the scan.
        virtual bool start_scan() = 0;
    };
}
