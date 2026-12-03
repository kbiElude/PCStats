#pragma once

#include "../app/i_window_controller.h"
#include "../net/wifi_scanner.h"
#include "i_network_list_view_listener.h"
#include "network_list_view.h"
#include "types.h"

namespace PCStats::Device::WifiSetup
{
    // Drives the network list window: scans when asked to, or when opened without a list, and passes on the chosen network.
    class NetworkListController : public App::IWindowController,
                                  public INetworkListViewListener
    {
    public:
        NetworkListController(Net::IWifiRadio&         in_radio,
                              const NetworkChosenFunc& in_on_network_chosen_func);

        UI::Screens::IScreen& get_screen         ()                                override;
        void                  on_enter           ()                                override;
        void                  on_network_selected(const uint32_t in_network_index) override;
        void                  on_rescan_requested()                                override;
        void                  tick               (const uint32_t in_now_ms)        override;

    private:
        void show_scan_state();

        const NetworkChosenFunc m_on_network_chosen_func;
        Net::WifiScanner        m_scanner;
        NetworkListView         m_view;
    };
}
