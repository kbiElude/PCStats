#include "network_list_controller.h"

#include <cstdlib>

PCStats::Device::WifiSetup::NetworkListController::NetworkListController(Net::IWifiRadio&         in_radio,
                                                                         const NetworkChosenFunc& in_on_network_chosen_func)
    :m_on_network_chosen_func(in_on_network_chosen_func),
     m_scanner               (in_radio),
     m_view                  (*this)
{
}

PCStats::Device::UI::Screens::IScreen& PCStats::Device::WifiSetup::NetworkListController::get_screen()
{
    return m_view;
}

void PCStats::Device::WifiSetup::NetworkListController::on_enter()
{
    const bool               is_list_empty = m_scanner.get_networks().empty();
    const Net::WifiScanState scan_state    = m_scanner.get_state();

    const bool has_cached_list = scan_state    == Net::WifiScanState::SUCCEEDED &&
                                 is_list_empty == false;

    // The view still shows a cached list, scrolled as it was left.
    if (has_cached_list == false)
    {
        on_rescan_requested();
    }
}

void PCStats::Device::WifiSetup::NetworkListController::on_network_selected(const uint32_t in_network_index)
{
    const Net::WifiNetworkVec& network_vec = m_scanner.get_networks();

    if (in_network_index < network_vec.size() )
    {
        m_on_network_chosen_func(network_vec[in_network_index]);
    }
}

void PCStats::Device::WifiSetup::NetworkListController::on_rescan_requested()
{
    m_scanner.start();

    show_scan_state();
}

void PCStats::Device::WifiSetup::NetworkListController::show_scan_state()
{
    switch (m_scanner.get_state() )
    {
        case Net::WifiScanState::FAILED:
        {
            m_view.show_scan_failure();

            break;
        }

        case Net::WifiScanState::RUNNING:
        {
            m_view.show_scanning();

            break;
        }

        case Net::WifiScanState::SUCCEEDED:
        {
            m_view.show_networks(m_scanner.get_networks() );

            break;
        }

        case Net::WifiScanState::IDLE:
        default:
        {
            abort();
        }
    }
}

void PCStats::Device::WifiSetup::NetworkListController::tick(const uint32_t)
{
    const bool has_changed = m_scanner.tick();

    if (has_changed)
    {
        show_scan_state();
    }
}
