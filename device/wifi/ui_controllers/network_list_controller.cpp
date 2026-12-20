#include "network_list_controller.h"

#include <cstdlib>

PCStats::Device::Wifi::UIControllers::NetworkListController::NetworkListController(Wifi::IWifiRadio&                in_radio,
                                                                                   const Wifi::NetworkStateManager& in_network_state_manager,
                                                                                   const UI::Widgets::ActionFunc&   in_on_back_func,
                                                                                   const NetworkChosenFunc&         in_on_network_chosen_func)
    :m_network_state_manager (in_network_state_manager),
     m_on_back_func          (in_on_back_func),
     m_on_network_chosen_func(in_on_network_chosen_func),
     m_scanner               (in_radio),
     m_view                  (*this)
{
}

PCStats::Device::UI::Screens::IScreen& PCStats::Device::Wifi::UIControllers::NetworkListController::get_screen()
{
    return m_view;
}

void PCStats::Device::Wifi::UIControllers::NetworkListController::on_back_requested()
{
    m_on_back_func();
}

void PCStats::Device::Wifi::UIControllers::NetworkListController::on_enter()
{
    const bool                has_network   = m_network_state_manager.has_network();
    const bool                is_list_empty = m_scanner.get_networks().empty();
    const Wifi::WifiScanState scan_state    = m_scanner.get_state();

    m_view.show_back_button(has_network);

    const bool has_cached_list = scan_state    == Wifi::WifiScanState::SUCCEEDED &&
                                 is_list_empty == false;

    // The view still shows a cached list, scrolled as it was left.
    if (has_cached_list == false)
    {
        on_rescan_requested();
    }
}

void PCStats::Device::Wifi::UIControllers::NetworkListController::on_network_selected(const uint32_t in_network_index)
{
    const Wifi::WifiNetworkVec& network_vec = m_scanner.get_networks();

    if (in_network_index < network_vec.size() )
    {
        m_on_network_chosen_func(network_vec[in_network_index]);
    }
}

void PCStats::Device::Wifi::UIControllers::NetworkListController::on_rescan_requested()
{
    m_scanner.start();

    show_scan_state();
}

void PCStats::Device::Wifi::UIControllers::NetworkListController::show_scan_state()
{
    switch (m_scanner.get_state() )
    {
        case Wifi::WifiScanState::FAILED:
        {
            m_view.show_scan_failure();

            break;
        }

        case Wifi::WifiScanState::RUNNING:
        {
            m_view.show_scanning();

            break;
        }

        case Wifi::WifiScanState::SUCCEEDED:
        {
            m_view.show_networks(m_scanner.get_networks() );

            break;
        }

        case Wifi::WifiScanState::IDLE:
        default:
        {
            ::abort();
        }
    }
}

void PCStats::Device::Wifi::UIControllers::NetworkListController::tick(const uint32_t)
{
    const bool has_changed = m_scanner.tick();

    if (has_changed)
    {
        show_scan_state();
    }
}
