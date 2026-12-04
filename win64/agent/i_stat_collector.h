#pragma once

#include <cstdint>

#include "../../protocol/types.h"
#include "types.h"

namespace PCStats::Win64::Agent
{
    // One source of stats of this PC.
    class IStatCollector
    {
    public:
        virtual ~IStatCollector() = default;

        // Adds the stats provided, with their limits as they are now.
        virtual void append_descriptors(Protocol::StatDescriptorVec* inout_stat_vec_ptr) const = 0;
        // Adds a sample of each, covering the time since the last call. The host id is left to the caller.
        virtual void collect(StatSampleVec* inout_sample_vec_ptr) = 0;
        // How long to leave between collections; zero: as often as samples are sent.
        virtual uint32_t get_min_interval_ms() const = 0;
    };
}
