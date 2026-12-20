#include "memory_usage_collector.h"

#include <windows.h>

// Needs windows.h before it.
#include <psapi.h>

void PCStats::Win64::Agent::MemoryUsageCollector::append_descriptors(Protocol::StatDescriptorVec* inout_stat_vec_ptr) const
{
    Usage usage;

    const bool is_read = read_usage(&usage);

    if (is_read)
    {
        inout_stat_vec_ptr->push_back({{""}, static_cast<uint32_t>(StatId::COMMITTED), Protocol::StatKind::GRAPH, usage.commit_limit_gb, "Committed", "GB"});
        inout_stat_vec_ptr->push_back({{""}, static_cast<uint32_t>(StatId::PHYSICAL),  Protocol::StatKind::GRAPH, usage.ram_gb,          "Physical",  "GB"});
    }
}

void PCStats::Win64::Agent::MemoryUsageCollector::collect(StatSampleVec* inout_sample_vec_ptr)
{
    Usage usage;

    const bool is_read = read_usage(&usage);

    if (is_read)
    {
        inout_sample_vec_ptr->push_back({0, {}, static_cast<uint32_t>(StatId::COMMITTED), {usage.committed_gb}});
        inout_sample_vec_ptr->push_back({0, {}, static_cast<uint32_t>(StatId::PHYSICAL),  {usage.physical_gb}});
    }
}

uint32_t PCStats::Win64::Agent::MemoryUsageCollector::get_min_interval_ms() const
{
    return 0;
}

bool PCStats::Win64::Agent::MemoryUsageCollector::read_usage(Usage* out_usage_ptr)
{
    constexpr double N_BYTES_PER_GB = 1024.0 * 1024.0 * 1024.0;

    PERFORMANCE_INFORMATION information = {};

    const bool result = (::GetPerformanceInfo(&information,
                                              sizeof(information) ) != FALSE);

    if (result)
    {
        const double gb_per_page = static_cast<double>(information.PageSize) / N_BYTES_PER_GB;
        const size_t n_used      = information.PhysicalTotal - information.PhysicalAvailable;

        out_usage_ptr->commit_limit_gb = static_cast<float>(static_cast<double>(information.CommitLimit)   * gb_per_page);
        out_usage_ptr->committed_gb    = static_cast<float>(static_cast<double>(information.CommitTotal)   * gb_per_page);
        out_usage_ptr->physical_gb     = static_cast<float>(static_cast<double>(n_used)                    * gb_per_page);
        out_usage_ptr->ram_gb          = static_cast<float>(static_cast<double>(information.PhysicalTotal) * gb_per_page);
    }

    return result;
}
