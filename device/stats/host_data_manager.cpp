#include "host_data_manager.h"

#include <algorithm>

namespace PCStats::Device::Stats
{
    // A key holds the host's id above the stat's.
    static constexpr uint32_t N_STAT_ID_BITS = 32;
}

PCStats::Device::Stats::HostDataManager::HostDataManager(const ClockFunc& in_clock_func,
                                                         const uint32_t   in_n_history_columns)
    :m_clock_func       (in_clock_func),
     m_n_history_columns(in_n_history_columns)
{
}

void PCStats::Device::Stats::HostDataManager::add_sample(const Protocol::StatSample& in_sample)
{
    {
        std::lock_guard<std::mutex> lock(m_state.mutex);

        HostRecord* record_ptr = find_record_ptr(in_sample.host_id);

        if (record_ptr != nullptr)
        {
            const uint32_t now_ms = m_clock_func();

            hear(now_ms,
                 record_ptr);

            for (const Protocol::StatDescriptor& stat : record_ptr->descriptor.stat_vec)
            {
                if (stat.id == in_sample.stat_id)
                {
                    store_sample(stat,
                                 in_sample,
                                 now_ms);
                }
            }
        }
    }
}

void PCStats::Device::Stats::HostDataManager::announce_host(const Protocol::HostDescriptor& in_descriptor)
{
    {
        std::lock_guard<std::mutex> lock(m_state.mutex);

        const uint32_t now_ms     = m_clock_func();
        HostRecord*    record_ptr = find_record_ptr(in_descriptor.id);

        if (record_ptr == nullptr)
        {
            HostRecord record;

            record.descriptor    = in_descriptor;
            record.last_heard_ms = now_ms;

            m_state.host_vec.push_back(record);

            m_state.revision++;
        }
        else
        {
            const bool is_unchanged = has_same_layout(record_ptr->descriptor,
                                                      in_descriptor);

            if (is_unchanged == false)
            {
                m_state.revision++;
            }

            // The limits may change without the layout doing so.
            record_ptr->descriptor = in_descriptor;

            hear(now_ms,
                 record_ptr);
        }
    }
}

const PCStats::Device::Stats::HostDataManager::StatData* PCStats::Device::Stats::HostDataManager::find_data_ptr(const uint32_t in_host_id,
                                                                                                                const uint32_t in_stat_id) const
{
    const auto iterator = m_state.data_map.find(make_key(in_host_id, in_stat_id) );

    return (iterator != m_state.data_map.end() ) ? &iterator->second
                                                 : nullptr;
}

PCStats::Device::Stats::HostRecord* PCStats::Device::Stats::HostDataManager::find_record_ptr(const uint32_t in_host_id)
{
    HostRecord* result_ptr = nullptr;

    for (HostRecord& record : m_state.host_vec)
    {
        if (record.descriptor.id == in_host_id)
        {
            result_ptr = &record;
        }
    }

    return result_ptr;
}

uint32_t PCStats::Device::Stats::HostDataManager::get_data_serial(const uint32_t in_host_id,
                                                                  const uint32_t in_stat_id) const
{
    uint32_t result = 0;

    {
        std::lock_guard<std::mutex> lock(m_state.mutex);

        const StatData* data_ptr = find_data_ptr(in_host_id,
                                                 in_stat_id);

        if (data_ptr != nullptr)
        {
            result = data_ptr->serial;
        }
    }

    return result;
}

bool PCStats::Device::Stats::HostDataManager::get_graph(const uint32_t    in_host_id,
                                                        const uint32_t    in_stat_id,
                                                        const GraphSpan   in_span,
                                                        ChannelValuesVec* out_channel_vec_ptr) const
{
    bool result = false;

    {
        std::lock_guard<std::mutex> lock(m_state.mutex);

        const StatData* data_ptr = find_data_ptr(in_host_id,
                                                 in_stat_id);

        if (data_ptr              != nullptr &&
            data_ptr->history_ptr != nullptr)
        {
            const SeriesHistory& history    = *data_ptr->history_ptr;
            const uint32_t       n_channels = history.get_n_channels();
            const uint32_t       n_columns  = history.get_n_columns (in_span);

            out_channel_vec_ptr->assign(n_channels,
                                        Protocol::ValueVec(n_columns) );

            for (uint32_t n_channel = 0; n_channel < n_channels; n_channel++)
            {
                for (uint32_t n_column = 0; n_column < n_columns; n_column++)
                {
                    (*out_channel_vec_ptr)[n_channel][n_column] = history.get_value(in_span,
                                                                                    n_column,
                                                                                    n_channel);
                }
            }

            result = true;
        }
    }

    return result;
}

bool PCStats::Device::Stats::HostDataManager::get_host(const uint32_t in_host_id,
                                                       HostRecord*    out_record_ptr) const
{
    bool result = false;

    {
        std::lock_guard<std::mutex> lock(m_state.mutex);

        for (const HostRecord& record : m_state.host_vec)
        {
            if (record.descriptor.id == in_host_id)
            {
                *out_record_ptr = record;
                result          = true;
            }
        }
    }

    return result;
}

PCStats::Device::Stats::HostRecordVec PCStats::Device::Stats::HostDataManager::get_hosts() const
{
    HostRecordVec result;

    {
        std::lock_guard<std::mutex> lock(m_state.mutex);

        result = m_state.host_vec;
    }

    return result;
}

bool PCStats::Device::Stats::HostDataManager::get_latest(const uint32_t        in_host_id,
                                                         const uint32_t        in_stat_id,
                                                         Protocol::StatSample* out_sample_ptr) const
{
    bool result = false;

    {
        std::lock_guard<std::mutex> lock(m_state.mutex);

        const StatData* data_ptr = find_data_ptr(in_host_id,
                                                 in_stat_id);

        if (data_ptr != nullptr)
        {
            *out_sample_ptr = data_ptr->latest;
            result          = true;
        }
    }

    return result;
}

uint32_t PCStats::Device::Stats::HostDataManager::get_revision() const
{
    uint32_t result = 0;

    {
        std::lock_guard<std::mutex> lock(m_state.mutex);

        result = m_state.revision;
    }

    return result;
}

bool PCStats::Device::Stats::HostDataManager::has_same_layout(const Protocol::HostDescriptor& in_first,
                                                              const Protocol::HostDescriptor& in_second)
{
    const auto is_same_stat_func = [](const Protocol::StatDescriptor& in_first_stat, const Protocol::StatDescriptor& in_second_stat)
    {
        return in_first_stat.id   == in_second_stat.id   &&
               in_first_stat.kind == in_second_stat.kind &&
               in_first_stat.name == in_second_stat.name;
    };

    bool result = in_first.name            == in_second.name            &&
                  in_first.stat_vec.size() == in_second.stat_vec.size();

    if (result)
    {
        result = std::equal(in_first.stat_vec.begin (),
                            in_first.stat_vec.end   (),
                            in_second.stat_vec.begin(),
                            is_same_stat_func);
    }

    return result;
}

void PCStats::Device::Stats::HostDataManager::hear(const uint32_t in_now_ms,
                                                   HostRecord*    inout_record_ptr)
{
    inout_record_ptr->last_heard_ms = in_now_ms;

    if (inout_record_ptr->is_stale)
    {
        inout_record_ptr->is_stale = false;

        m_state.revision++;
    }
}

uint64_t PCStats::Device::Stats::HostDataManager::make_key(const uint32_t in_host_id,
                                                           const uint32_t in_stat_id)
{
    return (static_cast<uint64_t>(in_host_id) << N_STAT_ID_BITS) | in_stat_id;
}

void PCStats::Device::Stats::HostDataManager::mark_host_stale(const uint32_t in_host_id)
{
    {
        std::lock_guard<std::mutex> lock(m_state.mutex);

        HostRecord* record_ptr = find_record_ptr(in_host_id);

        if (record_ptr           != nullptr &&
            record_ptr->is_stale == false)
        {
            record_ptr->is_stale = true;

            m_state.revision++;
        }
    }
}

void PCStats::Device::Stats::HostDataManager::pin_host(const uint32_t in_host_id)
{
    {
        std::lock_guard<std::mutex> lock(m_state.mutex);

        m_state.pinned_host_id = in_host_id;
    }
}

bool PCStats::Device::Stats::HostDataManager::read_and_reset_frame(const uint32_t      in_host_id,
                                                                   const uint32_t      in_stat_id,
                                                                   Protocol::ValueVec* out_average_vec_ptr,
                                                                   Protocol::ValueVec* out_peak_vec_ptr)
{
    bool result = false;

    {
        std::lock_guard<std::mutex> lock(m_state.mutex);

        const auto iterator = m_state.data_map.find(make_key(in_host_id, in_stat_id) );

        if (iterator != m_state.data_map.end() )
        {
            result = iterator->second.aggregator.read_and_reset(out_average_vec_ptr,
                                                                out_peak_vec_ptr);
        }
    }

    return result;
}

void PCStats::Device::Stats::HostDataManager::refresh()
{
    {
        std::lock_guard<std::mutex> lock(m_state.mutex);

        const uint32_t now_ms = m_clock_func();

        for (size_t n_host = 0; n_host < m_state.host_vec.size(); )
        {
            HostRecord&    record    = m_state.host_vec[n_host];
            const uint32_t silent_ms = now_ms - record.last_heard_ms;

            const bool is_expired = silent_ms            >= REMOVAL_MS             &&
                                    record.descriptor.id != m_state.pinned_host_id;

            if (record.is_stale == false    &&
                silent_ms       >= STALE_MS)
            {
                record.is_stale = true;

                m_state.revision++;
            }

            if (is_expired)
            {
                remove_data           (record.descriptor.id);
                m_state.host_vec.erase(m_state.host_vec.begin() + n_host);

                m_state.revision++;
            }
            else
            {
                n_host++;
            }
        }
    }
}

void PCStats::Device::Stats::HostDataManager::remove_data(const uint32_t in_host_id)
{
    const uint64_t end_key   = make_key(in_host_id + 1,
                                        0);
    const uint64_t first_key = make_key(in_host_id,
                                        0);

    m_state.data_map.erase(m_state.data_map.lower_bound(first_key),
                           m_state.data_map.lower_bound(end_key) );
}

void PCStats::Device::Stats::HostDataManager::store_sample(const Protocol::StatDescriptor& in_stat,
                                                           const Protocol::StatSample&     in_sample,
                                                           const uint32_t                  in_now_ms)
{
    const uint64_t key  = make_key(in_sample.host_id,
                                   in_sample.stat_id);
    StatData&      data = m_state.data_map[key];

    data.latest = in_sample;
    data.serial++;

    if (in_stat.kind == Protocol::StatKind::BARS)
    {
        data.aggregator.add(in_sample.value_vec);
    }

    if (in_stat.kind == Protocol::StatKind::GRAPH)
    {
        const uint32_t n_channels = static_cast<uint32_t>(in_sample.value_vec.size() );

        const bool needs_history = data.history_ptr                   == nullptr    ||
                                   data.history_ptr->get_n_channels() != n_channels;

        if (needs_history)
        {
            data.history_ptr.reset(new SeriesHistory(n_channels,
                                                     m_n_history_columns) );
        }

        data.history_ptr->add(in_now_ms,
                              in_sample.value_vec);
    }
}
