#pragma once

#include "wifi/i_wifi_radio.h"

// A radio whose scan results the test dictates.
class FakeWifiRadio : public PCStats::Device::Wifi::IWifiRadio
{
public:
    PCStats::Device::Wifi::WifiScanState poll_scan(PCStats::Device::Wifi::WifiNetworkVec* out_network_vec_ptr) override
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
        PCStats::Device::Wifi::WifiNetwork network;

        network.name     = in_name_ptr;
        network.rssi_dbm = in_rssi_dbm;

        heard_vec.push_back(network);
    }

    bool                                  can_start       = true;
    PCStats::Device::Wifi::WifiNetworkVec heard_vec;
    int                                   n_scans_started = 0;
    PCStats::Device::Wifi::WifiScanState  state           = PCStats::Device::Wifi::WifiScanState::RUNNING;
};
