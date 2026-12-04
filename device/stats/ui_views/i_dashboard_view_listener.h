#pragma once

#include <cstdint>

namespace PCStats::Device::Stats::UIViews
{
    // What the user can ask of the dashboard.
    class IDashboardViewListener
    {
    public:
        virtual ~IDashboardViewListener() = default;

        virtual void on_graph_tapped  ()                              = 0;
        virtual void on_host_selected (const uint32_t in_host_index)  = 0;
        virtual void on_stat_selected (const uint32_t in_stat_index)  = 0;
        virtual void on_wifi_requested()                              = 0;
    };
}
