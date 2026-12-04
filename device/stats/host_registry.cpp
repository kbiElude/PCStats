#include "host_registry.h"

#include <algorithm>

namespace PCStats::Device::Stats
{
    // A key holds the host's id above the stat's.
    static constexpr uint32_t N_STAT_ID_BITS = 32;
}

void PCStats::Device::Stats::HostRegistry::apply(const StatsUpdate& in_update,
                                                 const uint32_t     in_now_ms)
{
    for (const HostDescriptor& descriptor : in_update.host_vec)
    {
        apply_announcement(descriptor,
                           in_now_ms);
    }

    for (const StatSample& sample : in_update.sample_vec)
    {
        apply_sample(sample,
                     in_now_ms);
    }
}

void PCStats::Device::Stats::HostRegistry::apply_announcement(const HostDescriptor& in_descriptor,
                                                              const uint32_t        in_now_ms)
{
    HostRecord* record_ptr = find_record_ptr(in_descriptor.id);

    if (record_ptr == nullptr)
    {
        HostRecord record;

        record.descriptor    = in_descriptor;
        record.last_heard_ms = in_now_ms;

        m_host_vec.push_back(record);

        m_revision++;
    }
    else
    {
        const bool is_unchanged = has_same_layout(record_ptr->descriptor,
                                                  in_descriptor);

        if (is_unchanged == false)
        {
            m_revision++;
        }

        // The limits may change without the layout doing so.
        record_ptr->descriptor = in_descriptor;

        hear(in_now_ms,
             record_ptr);
    }
}

void PCStats::Device::Stats::HostRegistry::apply_sample(const StatSample& in_sample,
                                                        const uint32_t    in_now_ms)
{
    HostRecord*           record_ptr = find_record_ptr(in_sample.host_id);
    const StatDescriptor* stat_ptr   = nullptr;

    if (record_ptr != nullptr)
    {
        for (const StatDescriptor& stat : record_ptr->descriptor.stat_vec)
        {
            if (stat.id == in_sample.stat_id)
            {
                stat_ptr = &stat;
            }
        }

        hear(in_now_ms,
             record_ptr);
    }

    // Samples of unannounced PCs or stats are ignored.
    if (stat_ptr != nullptr)
    {
        const uint64_t key  = make_key(in_sample.host_id,
                                       in_sample.stat_id);
        StatData&      data = m_data_map[key];

        data.latest = in_sample;

        if (stat_ptr->kind == StatKind::GRAPH)
        {
            const uint32_t n_channels = static_cast<uint32_t>(in_sample.value_vec.size() );

            const bool needs_history = data.history_ptr                   == nullptr    ||
                                       data.history_ptr->get_n_channels() != n_channels;

            if (needs_history)
            {
                data.history_ptr.reset(new SeriesHistory(n_channels) );
            }

            data.history_ptr->add(in_now_ms,
                                  in_sample.value_vec);
        }
    }
}

const PCStats::Device::Stats::HostRegistry::StatData* PCStats::Device::Stats::HostRegistry::find_data_ptr(const uint32_t in_host_id,
                                                                                                          const uint32_t in_stat_id) const
{
    const auto iterator = m_data_map.find(make_key(in_host_id, in_stat_id) );

    return (iterator != m_data_map.end() ) ? &iterator->second
                                           : nullptr;
}

const PCStats::Device::Stats::SeriesHistory* PCStats::Device::Stats::HostRegistry::find_history_ptr(const uint32_t in_host_id,
                                                                                                    const uint32_t in_stat_id) const
{
    const StatData* data_ptr = find_data_ptr(in_host_id,
                                             in_stat_id);

    return (data_ptr != nullptr) ? data_ptr->history_ptr.get()
                                 : nullptr;
}

const PCStats::Device::Stats::HostRecord* PCStats::Device::Stats::HostRegistry::find_host_ptr(const uint32_t in_host_id) const
{
    const HostRecord* result_ptr = nullptr;

    for (const HostRecord& record : m_host_vec)
    {
        if (record.descriptor.id == in_host_id)
        {
            result_ptr = &record;
        }
    }

    return result_ptr;
}

const PCStats::Device::Stats::StatSample* PCStats::Device::Stats::HostRegistry::find_latest_ptr(const uint32_t in_host_id,
                                                                                                const uint32_t in_stat_id) const
{
    const StatData* data_ptr = find_data_ptr(in_host_id,
                                             in_stat_id);

    return (data_ptr != nullptr) ? &data_ptr->latest
                                 : nullptr;
}

PCStats::Device::Stats::HostRecord* PCStats::Device::Stats::HostRegistry::find_record_ptr(const uint32_t in_host_id)
{
    HostRecord* result_ptr = nullptr;

    for (HostRecord& record : m_host_vec)
    {
        if (record.descriptor.id == in_host_id)
        {
            result_ptr = &record;
        }
    }

    return result_ptr;
}

const PCStats::Device::Stats::HostRecordVec& PCStats::Device::Stats::HostRegistry::get_hosts() const
{
    return m_host_vec;
}

uint32_t PCStats::Device::Stats::HostRegistry::get_revision() const
{
    return m_revision;
}

bool PCStats::Device::Stats::HostRegistry::has_same_layout(const HostDescriptor& in_first,
                                                           const HostDescriptor& in_second)
{
    const auto is_same_stat_func = [](const StatDescriptor& in_first_stat, const StatDescriptor& in_second_stat)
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

void PCStats::Device::Stats::HostRegistry::hear(const uint32_t in_now_ms,
                                                HostRecord*    inout_record_ptr)
{
    inout_record_ptr->last_heard_ms = in_now_ms;

    if (inout_record_ptr->is_stale)
    {
        inout_record_ptr->is_stale = false;

        m_revision++;
    }
}

uint64_t PCStats::Device::Stats::HostRegistry::make_key(const uint32_t in_host_id,
                                                        const uint32_t in_stat_id)
{
    return (static_cast<uint64_t>(in_host_id) << N_STAT_ID_BITS) | in_stat_id;
}

void PCStats::Device::Stats::HostRegistry::refresh(const uint32_t in_now_ms,
                                                   const uint32_t in_kept_host_id)
{
    for (size_t n_host = 0; n_host < m_host_vec.size(); )
    {
        HostRecord&    record    = m_host_vec[n_host];
        const uint32_t silent_ms = in_now_ms - record.last_heard_ms;

        const bool is_expired = silent_ms            >= REMOVAL_MS      &&
                                record.descriptor.id != in_kept_host_id;

        if (record.is_stale == false    &&
            silent_ms       >= STALE_MS)
        {
            record.is_stale = true;

            m_revision++;
        }

        if (is_expired)
        {
            remove_data     (record.descriptor.id);
            m_host_vec.erase(m_host_vec.begin() + n_host);

            m_revision++;
        }
        else
        {
            n_host++;
        }
    }
}

void PCStats::Device::Stats::HostRegistry::remove_data(const uint32_t in_host_id)
{
    const uint64_t end_key   = make_key(in_host_id + 1,
                                        0);
    const uint64_t first_key = make_key(in_host_id,
                                        0);

    m_data_map.erase(m_data_map.lower_bound(first_key),
                     m_data_map.lower_bound(end_key) );
}
