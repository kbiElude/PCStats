#pragma once

#include "i_wifi_credential_store.h"

namespace PCStats::Device::Wifi
{
    // Keeps the network in the board's flash, unencrypted.
    class NvsWifiCredentialStore : public IWifiCredentialStore
    {
    public:
        bool load(WifiCredentials*       out_credentials_ptr) override;
        void save(const WifiCredentials& in_credentials)      override;
    };
}
