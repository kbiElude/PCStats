#include "dashboard_selection.h"

#include <algorithm>

#include "series_history.h"

void PCStats::Device::Stats::DashboardSelection::cycle_graph_span()
{
    const uint32_t next_span = (static_cast<uint32_t>(m_graph_span) + 1) % SeriesHistory::N_SPANS;

    m_graph_span = static_cast<GraphSpan>(next_span);
}

PCStats::Device::Stats::GraphSpan PCStats::Device::Stats::DashboardSelection::get_graph_span() const
{
    return m_graph_span;
}

uint32_t PCStats::Device::Stats::DashboardSelection::get_host_id() const
{
    return m_host_id;
}

uint32_t PCStats::Device::Stats::DashboardSelection::get_stat_id() const
{
    return m_stat_id;
}

bool PCStats::Device::Stats::DashboardSelection::keep_valid(const HostRecordVec& in_host_vec)
{
    const uint32_t    host_id_before = m_host_id;
    const HostRecord* record_ptr     = nullptr;
    const uint32_t    stat_id_before = m_stat_id;

    for (const HostRecord& record : in_host_vec)
    {
        if (record.descriptor.id == m_host_id)
        {
            record_ptr = &record;
        }
    }

    if (record_ptr == nullptr)
    {
        m_host_id = 0;

        if (in_host_vec.empty() == false)
        {
            record_ptr = &in_host_vec.front();
            m_host_id  = record_ptr->descriptor.id;
        }
    }

    if (record_ptr != nullptr)
    {
        const StatDescriptorVec& stat_vec = record_ptr->descriptor.stat_vec;
        const uint32_t           stat_id  = m_stat_id;

        const auto is_selected_func = [stat_id](const StatDescriptor& in_stat)
        {
            return in_stat.id == stat_id;
        };

        const bool is_offered = std::any_of(stat_vec.begin(),
                                            stat_vec.end  (),
                                            is_selected_func);

        if (is_offered       == false &&
            stat_vec.empty() == false)
        {
            m_stat_id = stat_vec.front().id;
        }
    }

    return m_host_id != host_id_before ||
           m_stat_id != stat_id_before;
}

void PCStats::Device::Stats::DashboardSelection::select_host(const uint32_t in_host_id)
{
    m_host_id = in_host_id;
}

void PCStats::Device::Stats::DashboardSelection::select_stat(const uint32_t in_stat_id)
{
    m_stat_id = in_stat_id;
}
