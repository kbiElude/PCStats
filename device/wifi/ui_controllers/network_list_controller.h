#pragma once

#include "../../app/i_window_controller.h"
#include "../../ui/widgets/types.h"
#include "../network_state_manager.h"
#include "../ui_views/i_network_list_view_listener.h"
#include "../ui_views/network_list_view.h"
#include "../wifi_scanner.h"
#include "types.h"

namespace PCStats::Device::Wifi::UIControllers
{
    // Drives the network list window: scans when asked to, or when opened without a list, passes on the chosen network
    // and offers the way back to an established one.
    class NetworkListController : public App::IWindowController,
                                  public UIViews::INetworkListViewListener
    {
    public:
        NetworkListController(Wifi::IWifiRadio&                in_radio,
                              const Wifi::NetworkStateManager& in_network_state_manager,
                              const UI::Widgets::ActionFunc&   in_on_back_func,
                              const NetworkChosenFunc&         in_on_network_chosen_func);

        UI::Screens::IScreen& get_screen         ()                                override;
        void                  on_back_requested  ()                                override;
        void                  on_enter           ()                                override;
        void                  on_network_selected(const uint32_t in_network_index) override;
        void                  on_rescan_requested()                                override;
        void                  tick               (const uint32_t in_now_ms)        override;

    private:
        void show_scan_state();

        const Wifi::NetworkStateManager& m_network_state_manager;
        const UI::Widgets::ActionFunc    m_on_back_func;
        const NetworkChosenFunc          m_on_network_chosen_func;
        Wifi::WifiScanner                m_scanner;
        UIViews::NetworkListView         m_view;
    };
}
