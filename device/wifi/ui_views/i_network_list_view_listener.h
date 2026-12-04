#pragma once

#include <cstdint>

namespace PCStats::Device::Wifi::UIViews
{
    // What the user can ask of the network list.
    class INetworkListViewListener
    {
    public:
        virtual ~INetworkListViewListener() = default;

        virtual void on_back_requested() = 0;
        // The index is that of the network in the list last shown.
        virtual void on_network_selected(const uint32_t in_network_index) = 0;
        virtual void on_rescan_requested()                                = 0;
    };
}
