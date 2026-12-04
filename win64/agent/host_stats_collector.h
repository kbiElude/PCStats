#pragma once

#include <chrono>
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
        explicit HostStatsCollector(const bool in_is_process_list_enabled);

        // Replaces the output with a sample of every stat that is due.
        void collect (StatSampleVec*            out_sample_vec_ptr);
        void describe(Protocol::HostDescriptor* out_descriptor_ptr) const;

    private:
        struct ScheduledCollector
        {
            std::unique_ptr<IStatCollector>       collector_ptr;
            std::chrono::steady_clock::time_point next_due;
        };

        // Takes the collector over.
        void add_collector(IStatCollector* in_collector_ptr);

        std::vector<ScheduledCollector> m_collector_vec;
        const std::string               m_host_name;
        const uint32_t                  m_host_id;
    };
}
