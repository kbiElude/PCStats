#pragma once

#include <cstdint>

#include "types.h"

namespace PCStats::Device::Stats
{
    // What the user chose to look at: a host, one of its stats and the time span of graphs. For the UI thread.
    class DashboardSelection
    {
    public:
        void      cycle_graph_span();
        GraphSpan get_graph_span  ()                                   const;
        // Zero: none.
        uint32_t  get_host_id     ()                                   const;
        uint32_t  get_stat_id     ()                                   const;
        // Moves to what exists if the chosen host or stat does not; true if anything changed.
        bool      keep_valid      (const HostRecordVec& in_host_vec);
        // The same stat is kept, if the other host offers it.
        void      select_host     (const uint32_t       in_host_id);
        void      select_stat     (const uint32_t       in_stat_id);

    private:
        GraphSpan m_graph_span = GraphSpan::ONE_MINUTE;
        uint32_t  m_host_id    = 0;
        uint32_t  m_stat_id    = 0;
    };
}
