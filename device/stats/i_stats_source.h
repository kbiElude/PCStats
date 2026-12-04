#pragma once

#include <cstdint>

#include "types.h"

namespace PCStats::Device::Stats
{
    // Where PCs and their samples come from.
    class IStatsSource
    {
    public:
        virtual ~IStatsSource() = default;

        // Fills in what arrived since the last call; does not wait.
        virtual void poll(const uint32_t in_now_ms,
                          StatsUpdate*   out_update_ptr) = 0;
        // Tells the PCs how often to send.
        virtual void set_sample_rate(const uint32_t in_rate_hz) = 0;
    };
}
