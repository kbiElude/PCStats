#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace PCStats::Device::Wifi
{
    enum class WifiConnectionState
    {
        CONNECTED,
        CONNECTING,
        FAILED,
        IDLE
    };

    enum class WifiFailureReason
    {
        AUTHENTICATION,
        NETWORK_NOT_FOUND,
        OTHER,
        TIMEOUT
    };

    enum class WifiScanState
    {
        FAILED,
        IDLE,
        RUNNING,
        SUCCEEDED
    };

    struct WifiConnectionInfo
    {
        // Only after a failure.
        WifiFailureReason failure_reason = WifiFailureReason::OTHER;
        // Only when connected.
        std::string       ip_address;
        int32_t           rssi_dbm       = 0;
    };

    struct WifiCredentials
    {
        std::string name;
        // Empty for an open network.
        std::string password;
    };

    struct WifiConnectionOutcome
    {
        WifiCredentials    credentials;
        WifiConnectionInfo info;
        bool               is_connected = false;
    };

    struct WifiNetwork
    {
        bool        is_secured = false;
        std::string name;
        int32_t     rssi_dbm   = 0;
    };

    typedef std::vector<WifiNetwork> WifiNetworkVec;
}
