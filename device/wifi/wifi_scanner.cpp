#include "wifi_scanner.h"

#include <algorithm>

PCStats::Device::Wifi::WifiScanner::WifiScanner(IWifiRadio& in_radio)
    :m_radio(in_radio)
{
}

const PCStats::Device::Wifi::WifiNetworkVec& PCStats::Device::Wifi::WifiScanner::get_networks() const
{
    return m_network_vec;
}

PCStats::Device::Wifi::WifiScanState PCStats::Device::Wifi::WifiScanner::get_state() const
{
    return m_state;
}

PCStats::Device::Wifi::WifiNetworkVec PCStats::Device::Wifi::WifiScanner::merge_and_sort(const WifiNetworkVec& in_heard_vec)
{
    WifiNetworkVec result;
    WifiNetworkVec sorted_vec = in_heard_vec;

    const auto is_before_func = [](const WifiNetwork& in_first, const WifiNetwork& in_second)
    {
        return (in_first.rssi_dbm != in_second.rssi_dbm) ? in_first.rssi_dbm > in_second.rssi_dbm
                                                         : in_first.name     < in_second.name;
    };

    std::sort(sorted_vec.begin(),
              sorted_vec.end  (),
              is_before_func);

    // Strongest first, so the first access point of a name is the one to keep.
    for (const WifiNetwork& network : sorted_vec)
    {
        const auto is_same_name_func = [&network](const WifiNetwork& in_other)
        {
            return in_other.name == network.name;
        };

        const bool is_listed = std::any_of(result.begin(),
                                           result.end  (),
                                           is_same_name_func);

        if (network.name.empty() == false &&
            is_listed            == false)
        {
            result.push_back(network);
        }
    }

    return result;
}

void PCStats::Device::Wifi::WifiScanner::start()
{
    if (m_state != WifiScanState::RUNNING)
    {
        const bool is_started = m_radio.start_scan();

        m_network_vec.clear();

        m_state = is_started ? WifiScanState::RUNNING
                             : WifiScanState::FAILED;
    }
}

bool PCStats::Device::Wifi::WifiScanner::tick()
{
    bool result = false;

    if (m_state == WifiScanState::RUNNING)
    {
        WifiNetworkVec      heard_vec;
        const WifiScanState new_state = m_radio.poll_scan(&heard_vec);

        result = (new_state != WifiScanState::RUNNING);

        if (new_state == WifiScanState::SUCCEEDED)
        {
            m_network_vec = merge_and_sort(heard_vec);
        }

        m_state = new_state;
    }

    return result;
}
