#include "host_stats_collector.h"

#include "cpu_usage_collector.h"
#include "disk_throughput_collector.h"
#include "gpu_usage_collector.h"
#include "memory_usage_collector.h"
#include "network_throughput_collector.h"
#include "process_list_collector.h"
#include "utils.h"

PCStats::Win64::Agent::HostStatsCollector::HostStatsCollector(const bool in_is_process_list_enabled)
    :m_host_name(Utils::get_computer_name() ),
     m_host_id  (Utils::make_host_id(m_host_name) )
{
    // The board lists the stats in this order.
    add_collector(new CpuUsageCollector() );
    add_collector(new MemoryUsageCollector() );
    add_collector(new DiskThroughputCollector() );
    add_collector(new NetworkThroughputCollector() );
    add_collector(new GpuUsageCollector() );

    if (in_is_process_list_enabled)
    {
        add_collector(new ProcessListCollector() );
    }
}

void PCStats::Win64::Agent::HostStatsCollector::add_collector(IStatCollector* in_collector_ptr)
{
    ScheduledCollector collector;

    collector.collector_ptr.reset(in_collector_ptr);

    const std::chrono::milliseconds interval(in_collector_ptr->get_min_interval_ms() );

    collector.next_due = std::chrono::steady_clock::now() + interval;

    m_collector_vec.push_back(std::move(collector) );
}

void PCStats::Win64::Agent::HostStatsCollector::collect(StatSampleVec* out_sample_vec_ptr)
{
    const auto now = std::chrono::steady_clock::now();

    out_sample_vec_ptr->clear();

    for (ScheduledCollector& collector : m_collector_vec)
    {
        if (now >= collector.next_due)
        {
            const std::chrono::milliseconds interval(collector.collector_ptr->get_min_interval_ms() );

            collector.collector_ptr->collect(out_sample_vec_ptr);

            collector.next_due = now + interval;
        }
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

    for (const ScheduledCollector& collector : m_collector_vec)
    {
        collector.collector_ptr->append_descriptors(&out_descriptor_ptr->stat_vec);
    }
}
