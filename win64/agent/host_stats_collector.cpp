#include "host_stats_collector.h"

#include "cpu_usage_collector.h"
#include "memory_usage_collector.h"
#include "utils.h"

PCStats::Win64::Agent::HostStatsCollector::HostStatsCollector()
    :m_host_name(Utils::get_computer_name() ),
     m_host_id  (Utils::make_host_id(m_host_name) )
{
    // The board lists the stats in this order.
    m_collector_ptr_vec.emplace_back(new CpuUsageCollector() );
    m_collector_ptr_vec.emplace_back(new MemoryUsageCollector() );
}

void PCStats::Win64::Agent::HostStatsCollector::collect(StatSampleVec* out_sample_vec_ptr)
{
    out_sample_vec_ptr->clear();

    for (const std::unique_ptr<IStatCollector>& collector_ptr : m_collector_ptr_vec)
    {
        collector_ptr->collect(out_sample_vec_ptr);
    }

    for (Protocol::StatSample& sample : *out_sample_vec_ptr)
    {
        sample.host_id = m_host_id;
    }
}

void PCStats::Win64::Agent::HostStatsCollector::describe(Protocol::HostDescriptor* out_descriptor_ptr) const
{
    out_descriptor_ptr->id   = m_host_id;
    out_descriptor_ptr->name = m_host_name;

    out_descriptor_ptr->stat_vec.clear();

    for (const std::unique_ptr<IStatCollector>& collector_ptr : m_collector_ptr_vec)
    {
        collector_ptr->append_descriptors(&out_descriptor_ptr->stat_vec);
    }
}
