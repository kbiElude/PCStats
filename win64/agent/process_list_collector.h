#pragma once

#include <chrono>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include "i_stat_collector.h"
#include "types.h"

namespace PCStats::Win64::Agent
{
    // The busiest programs, with their share of all processors and the memory that is theirs alone. Processes of the
    // same program count as one.
    class ProcessListCollector : public IStatCollector
    {
    public:
        static constexpr uint32_t N_ROWS = 8;

        ProcessListCollector();

        void     append_descriptors (Protocol::StatDescriptorVec* inout_stat_vec_ptr) const override;
        void     collect            (StatSampleVec*               inout_sample_vec_ptr)     override;
        uint32_t get_min_interval_ms()                                                const override;

    private:
        typedef std::map<uint64_t, ProcessReading>    ProcessReadingMap;
        typedef std::chrono::steady_clock::time_point TimePoint;

        // By process id.
        ProcessReadingMap read_processes();

        std::vector<uint8_t> m_buffer_vec;
        ProcessReadingMap    m_previous_map;
        TimePoint            m_previous_time;
    };
}
