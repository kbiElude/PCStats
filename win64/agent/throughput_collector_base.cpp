#include "throughput_collector_base.h"

PCStats::Win64::Agent::ThroughputCollectorBase::ThroughputCollectorBase(const StatId       in_stat_id,
                                                                        const std::string& in_name,
                                                                        const std::string& in_incoming_name,
                                                                        const std::string& in_outgoing_name)
    :m_incoming_name(in_incoming_name),
     m_name         (in_name),
     m_outgoing_name(in_outgoing_name),
     m_stat_id      (in_stat_id)
{
}

void PCStats::Win64::Agent::ThroughputCollectorBase::append_descriptors(Protocol::StatDescriptorVec* inout_stat_vec_ptr) const
{
    inout_stat_vec_ptr->push_back({{m_incoming_name, m_outgoing_name},
                                   static_cast<uint32_t>(m_stat_id),
                                   Protocol::StatKind::GRAPH,
                                   /* max_value */ 0.0f,
                                   m_name,
                                   "MB/s"});
}

void PCStats::Win64::Agent::ThroughputCollectorBase::collect(StatSampleVec* inout_sample_vec_ptr)
{
    constexpr double N_BYTES_PER_MB = 1024.0 * 1024.0;

    const TransferCountMap count_map = read_counts();
    const TimePoint        now       = std::chrono::steady_clock::now();

    const double elapsed_s = std::chrono::duration<double>(now - m_previous_time).count();

    if (m_has_previous        &&
        elapsed_s      >  0.0)
    {
        uint64_t n_incoming_bytes = 0;
        uint64_t n_outgoing_bytes = 0;

        for (const auto& [device, counts] : count_map)
        {
            const auto previous = m_previous_count_map.find(device);

            // A device seen for the first time, or one whose counts started over, has no rate yet.
            if (previous                != m_previous_count_map.end()        &&
                counts.n_incoming_bytes >= previous->second.n_incoming_bytes &&
                counts.n_outgoing_bytes >= previous->second.n_outgoing_bytes)
            {
                n_incoming_bytes += counts.n_incoming_bytes - previous->second.n_incoming_bytes;
                n_outgoing_bytes += counts.n_outgoing_bytes - previous->second.n_outgoing_bytes;
            }
        }

        const float incoming_mb_s = static_cast<float>(static_cast<double>(n_incoming_bytes) / N_BYTES_PER_MB / elapsed_s);
        const float outgoing_mb_s = static_cast<float>(static_cast<double>(n_outgoing_bytes) / N_BYTES_PER_MB / elapsed_s);

        inout_sample_vec_ptr->push_back({0, {}, static_cast<uint32_t>(m_stat_id), {incoming_mb_s, outgoing_mb_s}});
    }

    m_has_previous       = true;
    m_previous_count_map = count_map;
    m_previous_time      = now;
}

uint32_t PCStats::Win64::Agent::ThroughputCollectorBase::get_min_interval_ms() const
{
    return 0;
}
