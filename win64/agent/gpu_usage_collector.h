#pragma once

#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#include "i_stat_collector.h"

namespace PCStats::Win64::Agent
{
    // Load and dedicated memory of the graphics card with the most of the latter, of any make. The load is that of its
    // busiest engine. Provides nothing on a PC without such a card.
    class GpuUsageCollector : public IStatCollector
    {
    public:
        GpuUsageCollector ();
        ~GpuUsageCollector();

        GpuUsageCollector           (const GpuUsageCollector&) = delete;
        GpuUsageCollector& operator=(const GpuUsageCollector&) = delete;

        void     append_descriptors (Protocol::StatDescriptorVec* inout_stat_vec_ptr) const override;
        void     collect            (StatSampleVec*               inout_sample_vec_ptr)     override;
        uint32_t get_min_interval_ms()                                                const override;

    private:
        // The instances of a counter and their values.
        typedef std::vector<std::pair<std::wstring, double>> InstanceVec;

        bool find_adapter();
        void open_query  ();

        static InstanceVec read_instances(void* in_counter);

        // How the counters' instance names refer to the card.
        std::wstring m_adapter_tag;
        void*        m_load_counter   = nullptr;
        void*        m_memory_counter = nullptr;
        float        m_memory_gb      = 0.0f;
        // Null: there is nothing to report.
        void*        m_query          = nullptr;
    };
}
