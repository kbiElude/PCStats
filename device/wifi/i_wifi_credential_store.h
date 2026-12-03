#pragma once

#include "types.h"

namespace PCStats::Device::Wifi
{
    // Remembers one network across restarts.
    class IWifiCredentialStore
    {
    public:
        virtual ~IWifiCredentialStore() = default;

        // False if no network is remembered.
        virtual bool load(WifiCredentials* out_credentials_ptr) = 0;
        // Replaces the remembered network.
        virtual void save(const WifiCredentials& in_credentials) = 0;
    };
}
