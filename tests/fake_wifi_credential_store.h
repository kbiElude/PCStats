#pragma once

#include "wifi/i_wifi_credential_store.h"

class FakeWifiCredentialStore : public PCStats::Device::Wifi::IWifiCredentialStore
{
public:
    bool load(PCStats::Device::Wifi::WifiCredentials* out_credentials_ptr) override
    {
        *out_credentials_ptr = saved;

        return (n_saves > 0);
    }

    void save(const PCStats::Device::Wifi::WifiCredentials& in_credentials) override
    {
        saved = in_credentials;
        n_saves++;
    }

    int                                    n_saves = 0;
    PCStats::Device::Wifi::WifiCredentials saved;
};
