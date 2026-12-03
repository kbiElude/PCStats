#include "nvs_wifi_credential_store.h"

#include <Preferences.h>

namespace PCStats::Device::Wifi
{
    static constexpr const char* NAME_KEY_PTR        = "name";
    static constexpr const char* PASSWORD_KEY_PTR    = "password";
    static constexpr const char* STORE_NAMESPACE_PTR = "pcstats_wifi";
}

bool PCStats::Device::Wifi::NvsWifiCredentialStore::load(WifiCredentials* out_credentials_ptr)
{
    Preferences preferences;
    bool        result      = false;

    // Opening read-only fails until something has been saved.
    result = preferences.begin(STORE_NAMESPACE_PTR,
                               /* readOnly */ true);

    if (result)
    {
        result = preferences.isKey(NAME_KEY_PTR);

        if (result)
        {
            out_credentials_ptr->name     = preferences.getString(NAME_KEY_PTR).c_str    ();
            out_credentials_ptr->password = preferences.getString(PASSWORD_KEY_PTR).c_str();
        }

        preferences.end();
    }

    return result;
}

void PCStats::Device::Wifi::NvsWifiCredentialStore::save(const WifiCredentials& in_credentials)
{
    Preferences preferences;

    const bool is_open = preferences.begin(STORE_NAMESPACE_PTR,
                                           /* readOnly */ false);

    if (is_open)
    {
        preferences.putString(NAME_KEY_PTR,
                              in_credentials.name.c_str() );
        preferences.putString(PASSWORD_KEY_PTR,
                              in_credentials.password.c_str() );
        preferences.end      ();
    }
}
