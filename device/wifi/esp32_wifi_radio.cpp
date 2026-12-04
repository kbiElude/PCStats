#include "esp32_wifi_radio.h"

#include <WiFi.h>

bool PCStats::Device::Wifi::Esp32WifiRadio::connect(const WifiCredentials& in_credentials)
{
    bool result = false;

    // The credentials are stored by our own store only.
    WiFi.persistent(/* persistent */ false);

    result = WiFi.mode(WIFI_STA);

    if (result)
    {
        register_event_handlers();
        disconnect             ();

        m_disconnect_reason = 0;
        m_has_address       = false;

        // Failures are reported by events; the returned status may be that of an earlier attempt.
        WiFi.begin(in_credentials.name.c_str    (),
                   in_credentials.password.c_str() );
    }

    return result;
}

void PCStats::Device::Wifi::Esp32WifiRadio::disconnect()
{
    // Retrying is the caller's decision until a connection stands.
    WiFi.setAutoReconnect(/* autoReconnect */ false);
    WiFi.disconnect      ();
}

PCStats::Device::Wifi::WifiFailureReason PCStats::Device::Wifi::Esp32WifiRadio::get_failure_reason(const uint32_t in_disconnect_reason)
{
    WifiFailureReason result = WifiFailureReason::OTHER;

    switch (in_disconnect_reason)
    {
        // What a wrong password usually produces.
        case WIFI_REASON_4WAY_HANDSHAKE_TIMEOUT:
        case WIFI_REASON_AUTH_FAIL:
        case WIFI_REASON_HANDSHAKE_TIMEOUT:
        case WIFI_REASON_MIC_FAILURE:
        {
            result = WifiFailureReason::AUTHENTICATION;

            break;
        }

        case WIFI_REASON_NO_AP_FOUND:
        {
            result = WifiFailureReason::NETWORK_NOT_FOUND;

            break;
        }

        default:
        {
            result = WifiFailureReason::OTHER;

            break;
        }
    }

    return result;
}

PCStats::Device::Wifi::WifiConnectionState PCStats::Device::Wifi::Esp32WifiRadio::poll_connection(WifiConnectionInfo* out_info_ptr)
{
    WifiConnectionState result = WifiConnectionState::CONNECTING;

    if (m_has_address)
    {
        read_link(out_info_ptr);

        result = WifiConnectionState::CONNECTED;

        // From now on a dropped link is restored by itself.
        WiFi.setAutoReconnect(/* autoReconnect */ true);
    }
    else
    {
        const uint32_t disconnect_reason = m_disconnect_reason.exchange(0);

        if (disconnect_reason != 0)
        {
            out_info_ptr->failure_reason = get_failure_reason(disconnect_reason);
            result                       = WifiConnectionState::FAILED;
        }
    }

    return result;
}

bool PCStats::Device::Wifi::Esp32WifiRadio::poll_link(WifiConnectionInfo* out_info_ptr)
{
    const bool is_up = m_has_address;

    if (is_up)
    {
        read_link(out_info_ptr);
    }

    return is_up;
}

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

void PCStats::Device::Wifi::Esp32WifiRadio::read_link(WifiConnectionInfo* out_info_ptr) const
{
    out_info_ptr->ip_address = WiFi.localIP().toString().c_str();
    out_info_ptr->rssi_dbm   = WiFi.RSSI();
}

void PCStats::Device::Wifi::Esp32WifiRadio::register_event_handlers()
{
    if (m_are_handlers_registered == false)
    {
        const auto on_address_func = [this](const arduino_event_id_t, const arduino_event_info_t)
        {
            m_has_address = true;
        };
        const auto on_disconnected_func = [this](const arduino_event_id_t, const arduino_event_info_t in_info)
        {
            const uint32_t disconnect_reason = in_info.wifi_sta_disconnected.reason;

            m_has_address = false;

            // Leaving of our own accord is not a failure.
            if (disconnect_reason != WIFI_REASON_ASSOC_LEAVE)
            {
                m_disconnect_reason = disconnect_reason;
            }
        };

        WiFi.onEvent(on_address_func,
                     ARDUINO_EVENT_WIFI_STA_GOT_IP);
        WiFi.onEvent(on_disconnected_func,
                     ARDUINO_EVENT_WIFI_STA_DISCONNECTED);

        m_are_handlers_registered = true;
    }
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
