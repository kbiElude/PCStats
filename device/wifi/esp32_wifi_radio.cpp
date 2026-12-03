#include "esp32_wifi_radio.h"

#include <WiFi.h>

PCStats::Device::Wifi::WifiScanState PCStats::Device::Wifi::Esp32WifiRadio::poll_scan(WifiNetworkVec* out_network_vec_ptr)
{
    const int16_t n_found = WiFi.scanComplete();
    WifiScanState result  = WifiScanState::RUNNING;

    if (n_found >= 0)
    {
        out_network_vec_ptr->clear();

        for (int16_t n_network = 0; n_network < n_found; n_network++)
        {
            WifiNetwork network;

            network.is_secured = (WiFi.encryptionType(n_network) != WIFI_AUTH_OPEN);
            network.name       = WiFi.SSID(n_network).c_str();
            network.rssi_dbm   = WiFi.RSSI(n_network);

            out_network_vec_ptr->push_back(network);
        }

        WiFi.scanDelete();

        result = WifiScanState::SUCCEEDED;
    }
    else
    if (n_found != WIFI_SCAN_RUNNING)
    {
        result = WifiScanState::FAILED;
    }

    return result;
}

bool PCStats::Device::Wifi::Esp32WifiRadio::start_scan()
{
    bool result = false;

    result = WiFi.mode(WIFI_STA);

    if (result)
    {
        WiFi.scanDelete();

        result = (WiFi.scanNetworks(/* async */ true) != WIFI_SCAN_FAILED);
    }

    return result;
}
