#pragma once

#include <cstdint>

#include "../stats/types.h"

namespace PCStats::Device::App
{
    // The user's choices of what the screens show: a host, one of its stats and the time span of graphs. For the UI
    // thread.
    class ScreenStateManager
    {
    public:
        void             cycle_graph_span();
        Stats::GraphSpan get_graph_span  ()                                        const;
        // Zero: none.
        uint32_t         get_host_id     ()                                        const;
        uint32_t         get_stat_id     ()                                        const;
        // Moves to what exists if the chosen host or stat does not; true if anything changed.
        bool             keep_valid      (const Stats::HostRecordVec& in_host_vec);
        // The same stat is kept, if the other host offers it.
        void             select_host     (const uint32_t              in_host_id);
        void             select_stat     (const uint32_t              in_stat_id);

    private:
        Stats::GraphSpan m_graph_span = Stats::GraphSpan::ONE_MINUTE;
        uint32_t         m_host_id    = 0;
        uint32_t         m_stat_id    = 0;
    };
}
