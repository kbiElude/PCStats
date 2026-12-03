#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace PCStats::Device::Wifi
{
    enum class WifiScanState
    {
        FAILED,
        IDLE,
        RUNNING,
        SUCCEEDED
    };

    struct WifiNetwork
    {
        bool        is_secured = false;
        std::string name;
        int32_t     rssi_dbm   = 0;
    };

    typedef std::vector<WifiNetwork> WifiNetworkVec;
}
