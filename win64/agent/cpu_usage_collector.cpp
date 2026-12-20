#include "cpu_usage_collector.h"

#include <algorithm>

#include <windows.h>

#include <intrin.h>

PCStats::Win64::Agent::CpuUsageCollector::CpuUsageCollector()
    :m_previous_idle_vec  (read_idle_cycles() ),
     m_previous_time_stamp(__rdtsc() )
{
}

void PCStats::Win64::Agent::CpuUsageCollector::append_descriptors(Protocol::StatDescriptorVec* inout_stat_vec_ptr) const
{
    constexpr float MAX_PERCENT = 100.0f;

    inout_stat_vec_ptr->push_back({{},   static_cast<uint32_t>(StatId::CPU_CORES), Protocol::StatKind::BARS,  MAX_PERCENT, "CPU cores", "%"});
    inout_stat_vec_ptr->push_back({{""}, static_cast<uint32_t>(StatId::CPU_TOTAL), Protocol::StatKind::GRAPH, MAX_PERCENT, "CPU total", "%"});
}

void PCStats::Win64::Agent::CpuUsageCollector::collect(StatSampleVec* inout_sample_vec_ptr)
{
    constexpr float MAX_PERCENT = 100.0f;

    const CycleVec idle_vec   = read_idle_cycles();
    const uint64_t time_stamp = __rdtsc();

    const uint64_t n_elapsed_cycles = time_stamp - m_previous_time_stamp;

    if (n_elapsed_cycles > 0                          &&
        idle_vec.size()  > 0                          &&
        idle_vec.size()  == m_previous_idle_vec.size() )
    {
        Protocol::StatSample core_sample;
        float                load_sum    = 0.0f;
        Protocol::StatSample total_sample;

        for (size_t n_processor = 0; n_processor < idle_vec.size(); n_processor++)
        {
            const uint64_t n_idle_cycles = idle_vec[n_processor] - m_previous_idle_vec[n_processor];
            const double   idle_share    = static_cast<double>(n_idle_cycles) / static_cast<double>(n_elapsed_cycles);
            const float    load          = std::clamp(MAX_PERCENT * static_cast<float>(1.0 - idle_share),
                                                      0.0f,
                                                      MAX_PERCENT);

            core_sample.value_vec.push_back(load);

            load_sum += load;
        }

        core_sample.stat_id    = static_cast<uint32_t>(StatId::CPU_CORES);
        total_sample.stat_id   = static_cast<uint32_t>(StatId::CPU_TOTAL);
        total_sample.value_vec = {load_sum / static_cast<float>(idle_vec.size() )};

        inout_sample_vec_ptr->push_back(core_sample);
        inout_sample_vec_ptr->push_back(total_sample);
    }

    m_previous_idle_vec   = idle_vec;
    m_previous_time_stamp = time_stamp;
}

uint32_t PCStats::Win64::Agent::CpuUsageCollector::get_min_interval_ms() const
{
    return 0;
}

PCStats::Win64::Agent::CpuUsageCollector::CycleVec PCStats::Win64::Agent::CpuUsageCollector::read_idle_cycles()
{
    const WORD n_groups = ::GetActiveProcessorGroupCount();
    CycleVec   result;

    for (WORD n_group = 0; n_group < n_groups; n_group++)
    {
        const DWORD          n_processors = ::GetActiveProcessorCount(n_group);
        std::vector<ULONG64> group_vec    (n_processors);
        ULONG                n_bytes      = static_cast<ULONG>(n_processors * sizeof(ULONG64) );

        const BOOL is_read = ::QueryIdleProcessorCycleTimeEx(n_group,
                                                             &n_bytes,
                                                             group_vec.data() );

        if (is_read)
        {
            result.insert(result.end(),
                          group_vec.begin(),
                          group_vec.end  () );
        }
    }

    return result;
}
