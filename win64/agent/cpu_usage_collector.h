#pragma once

#include <cstdint>
#include <vector>

#include "i_stat_collector.h"

namespace PCStats::Win64::Agent
{
    // The load of each logical processor and of all together, from the cycles each has spent idle. Accurate over
    // intervals of some tens of milliseconds, where the tick-based system times are not.
    class CpuUsageCollector : public IStatCollector
    {
    public:
        CpuUsageCollector();

        void     append_descriptors (Protocol::StatDescriptorVec* inout_stat_vec_ptr) const override;
        void     collect            (StatSampleVec*               inout_sample_vec_ptr)     override;
        uint32_t get_min_interval_ms()                                                const override;

    private:
        typedef std::vector<uint64_t> CycleVec;

        // One count per logical processor, over all processor groups.
        static CycleVec read_idle_cycles();

        CycleVec m_previous_idle_vec;
        uint64_t m_previous_time_stamp = 0;
    };
}
