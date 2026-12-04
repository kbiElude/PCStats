#pragma once

#include "i_stat_collector.h"

namespace PCStats::Win64::Agent
{
    // Committed memory against the commit limit, and physical memory in use against what is installed.
    class MemoryUsageCollector : public IStatCollector
    {
    public:
        void     append_descriptors (Protocol::StatDescriptorVec* inout_stat_vec_ptr) const override;
        void     collect            (StatSampleVec*               inout_sample_vec_ptr)     override;
        uint32_t get_min_interval_ms()                                                const override;

    private:
        struct Usage
        {
            float commit_limit_gb = 0.0f;
            float committed_gb    = 0.0f;
            float physical_gb     = 0.0f;
            float ram_gb          = 0.0f;
        };

        static bool read_usage(Usage* out_usage_ptr);
    };
}
