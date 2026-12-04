#pragma once

#include "wifi/i_wifi_radio.h"

// A radio whose scan and connection results the test dictates.
class FakeWifiRadio : public PCStats::Device::Wifi::IWifiRadio
{
public:
    bool connect(const PCStats::Device::Wifi::WifiCredentials& in_credentials) override
    {
        last_credentials = in_credentials;
        n_connects++;

        return can_connect;
    }

    void disconnect() override
    {
        n_disconnects++;
    }

    PCStats::Device::Wifi::WifiConnectionState poll_connection(PCStats::Device::Wifi::WifiConnectionInfo* out_info_ptr) override
    {
        const PCStats::Device::Wifi::WifiConnectionState result = connection_state;

        *out_info_ptr = connection_info;

        // A failure is reported once.
        if (result == PCStats::Device::Wifi::WifiConnectionState::FAILED)
        {
            connection_state = PCStats::Device::Wifi::WifiConnectionState::CONNECTING;
        }

        return result;
    }

    bool poll_link(PCStats::Device::Wifi::WifiConnectionInfo* out_info_ptr) override
    {
        *out_info_ptr = connection_info;

        return is_link_up;
    }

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

    bool                                       can_connect      = true;
    bool                                       can_start        = true;
    PCStats::Device::Wifi::WifiConnectionInfo  connection_info;
    PCStats::Device::Wifi::WifiConnectionState connection_state = PCStats::Device::Wifi::WifiConnectionState::CONNECTING;
    PCStats::Device::Wifi::WifiNetworkVec      heard_vec;
    bool                                       is_link_up       = false;
    PCStats::Device::Wifi::WifiCredentials     last_credentials;
    int                                        n_connects       = 0;
    int                                        n_disconnects    = 0;
    int                                        n_scans_started  = 0;
    PCStats::Device::Wifi::WifiScanState       state            = PCStats::Device::Wifi::WifiScanState::RUNNING;
};
