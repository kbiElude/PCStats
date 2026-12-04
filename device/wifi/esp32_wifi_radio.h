#pragma once

#include <atomic>
#include <cstdint>

#include "i_wifi_radio.h"

namespace PCStats::Device::Wifi
{
    class Esp32WifiRadio : public IWifiRadio
    {
    public:
        bool                connect        (const WifiCredentials& in_credentials)      override;
        void                disconnect     ()                                           override;
        WifiConnectionState poll_connection(WifiConnectionInfo*    out_info_ptr)        override;
        bool                poll_link      (WifiConnectionInfo*    out_info_ptr)        override;
        WifiScanState       poll_scan      (WifiNetworkVec*        out_network_vec_ptr) override;
        bool                start_scan     ()                                           override;

    private:
        void read_link              (WifiConnectionInfo* out_info_ptr) const;
        void register_event_handlers();

        static WifiFailureReason get_failure_reason(const uint32_t in_disconnect_reason);

        bool m_are_handlers_registered = false;
        // Written by the Wi-Fi event task, read by the main loop. Zero means no disconnect.
        std::atomic<uint32_t> m_disconnect_reason {0};
        std::atomic<bool>     m_has_address       {false};
    };
}
