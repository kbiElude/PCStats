#pragma once

#include "net/i_wifi_radio.h"

// A radio whose scan results the test dictates.
class FakeWifiRadio : public PCStats::Device::Net::IWifiRadio
{
public:
    PCStats::Device::Net::WifiScanState poll_scan(PCStats::Device::Net::WifiNetworkVec* out_network_vec_ptr) override
    {
        *out_network_vec_ptr = heard_vec;

        return state;
    }

    bool start_scan() override
    {
        n_scans_started++;

        return can_start;
    }

    void hear(const char*   in_name_ptr,
              const int32_t in_rssi_dbm)
    {
        PCStats::Device::Net::WifiNetwork network;

        network.name     = in_name_ptr;
        network.rssi_dbm = in_rssi_dbm;

        heard_vec.push_back(network);
    }

    bool                                 can_start       = true;
    PCStats::Device::Net::WifiNetworkVec heard_vec;
    int                                  n_scans_started = 0;
    PCStats::Device::Net::WifiScanState  state           = PCStats::Device::Net::WifiScanState::RUNNING;
};
