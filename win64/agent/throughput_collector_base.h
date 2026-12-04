#pragma once

#include <chrono>
#include <string>

#include "i_stat_collector.h"
#include "types.h"

namespace PCStats::Win64::Agent
{
    // A graph of two data rates, made from the byte counts of a set of devices.
    class ThroughputCollectorBase : public IStatCollector
    {
    public:
        void     append_descriptors (Protocol::StatDescriptorVec* inout_stat_vec_ptr) const override;
        void     collect            (StatSampleVec*               inout_sample_vec_ptr)     override;
        uint32_t get_min_interval_ms()                                                const override;

    protected:
        ThroughputCollectorBase(const StatId       in_stat_id,
                                const std::string& in_name,
                                const std::string& in_incoming_name,
                                const std::string& in_outgoing_name);

        // What each device has moved since it was started.
        virtual TransferCountMap read_counts() = 0;

    private:
        typedef std::chrono::steady_clock::time_point TimePoint;

        bool              m_has_previous = false;
        const std::string m_incoming_name;
        const std::string m_name;
        const std::string m_outgoing_name;
        TransferCountMap  m_previous_count_map;
        TimePoint         m_previous_time;
        const StatId      m_stat_id;
    };
}
