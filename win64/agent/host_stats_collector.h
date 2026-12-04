#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "../../protocol/types.h"
#include "i_stat_collector.h"
#include "types.h"

namespace PCStats::Win64::Agent
{
    // Everything this PC reports about itself: who it is, and the stats of all its collectors. It is not an
    // IStatCollector; it owns them.
    class HostStatsCollector
    {
    public:
        HostStatsCollector();

        // Replaces the output with a sample of every stat.
        void collect (StatSampleVec*            out_sample_vec_ptr);
        void describe(Protocol::HostDescriptor* out_descriptor_ptr) const;

    private:
        std::vector<std::unique_ptr<IStatCollector>> m_collector_ptr_vec;
        const std::string                            m_host_name;
        const uint32_t                               m_host_id;
    };
}
