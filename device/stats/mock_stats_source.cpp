#include "mock_stats_source.h"

#include <algorithm>

namespace PCStats::Device::Stats
{
    static constexpr uint32_t ID_COMMITTED  = 3;
    static constexpr uint32_t ID_CPU_CORES  = 1;
    static constexpr uint32_t ID_CPU_TOTAL  = 2;
    static constexpr uint32_t ID_DISK       = 5;
    static constexpr uint32_t ID_FANS       = 10;
    static constexpr uint32_t ID_GPU_LOAD   = 7;
    static constexpr uint32_t ID_GPU_MEMORY = 8;
    static constexpr uint32_t ID_NETWORK    = 6;
    static constexpr uint32_t ID_PHYSICAL   = 4;
    static constexpr uint32_t ID_PROCESSES  = 11;
    static constexpr uint32_t ID_TEMPS      = 9;
}

PCStats::Device::Stats::MockStatsSource::MockStatsSource()
{
    constexpr uint32_t N_DESKTOP_CORES = 16;
    constexpr uint32_t N_LAPTOP_CORES  = 8;
    constexpr uint32_t N_SERVER_CORES  = 64;
    constexpr uint32_t SERVER_ID       = 3;

    // The server has no graphics card, so it offers fewer stats.
    m_host_vec.push_back(make_host(1,
                                   "DESKTOP",
                                   N_DESKTOP_CORES,
                                   32.0f,
                                   12.0f) );
    m_host_vec.push_back(make_host(2,
                                   "LAPTOP",
                                   N_LAPTOP_CORES,
                                   16.0f,
                                   4.0f) );
    m_host_vec.push_back(make_host(SERVER_ID,
                                   "SERVER",
                                   N_SERVER_CORES,
                                   128.0f,
                                   0.0f) );
}

void PCStats::Device::Stats::MockStatsSource::add_process_table(const Host&  in_host,
                                                                StatsUpdate* out_update_ptr)
{
    static const char* const NAME_PTR_ARRAY[] = {"chrome", "devenv", "cl", "explorer", "Discord", "System", "python", "Code"};

    constexpr float MAX_MEMORY_MB = 2400.0f;

    StatSample sample;
    float      cpu_share = 40.0f;

    sample.host_id = in_host.descriptor.id;
    sample.stat_id = ID_PROCESSES;

    // Busiest first.
    for (const char* name_ptr : NAME_PTR_ARRAY)
    {
        const float memory_mb = get_random(50.0f,
                                           MAX_MEMORY_MB);

        cpu_share *= get_random(0.5f,
                                0.9f);

        sample.row_name_vec.push_back(name_ptr);
        sample.value_vec.push_back   (cpu_share);
        sample.value_vec.push_back   (memory_mb);
    }

    out_update_ptr->sample_vec.push_back(sample);
}

void PCStats::Device::Stats::MockStatsSource::add_samples(const Host&  in_host,
                                                          StatsUpdate* out_update_ptr) const
{
    float core_sum = 0.0f;

    for (const float core_load : in_host.core_vec)
    {
        core_sum += core_load;
    }

    {
        const float total_load = core_sum / static_cast<float>(in_host.core_vec.size() );

        const auto add_func = [&in_host, out_update_ptr](const uint32_t in_stat_id, const ValueVec& in_value_vec)
        {
            StatSample sample;

            sample.host_id   = in_host.descriptor.id;
            sample.stat_id   = in_stat_id;
            sample.value_vec = in_value_vec;

            out_update_ptr->sample_vec.push_back(sample);
        };

        add_func(ID_CPU_CORES,
                 in_host.core_vec);
        add_func(ID_CPU_TOTAL,
                 {total_load});
        add_func(ID_COMMITTED,
                 {in_host.committed_gb});
        add_func(ID_PHYSICAL,
                 {in_host.physical_gb});
        add_func(ID_DISK,
                 in_host.disk_vec);
        add_func(ID_NETWORK,
                 in_host.network_vec);
        add_func(ID_TEMPS,
                 {35.0f + total_load * 0.5f, 32.0f + in_host.gpu_load * 0.45f});

        if (in_host.gpu_total_gb > 0.0f)
        {
            add_func(ID_FANS,
                     {600.0f + total_load * 14.0f, 500.0f + total_load * 6.0f});
            add_func(ID_GPU_LOAD,
                     {in_host.gpu_load});
            add_func(ID_GPU_MEMORY,
                     {in_host.gpu_memory_gb});
        }
    }
}

void PCStats::Device::Stats::MockStatsSource::advance(Host* inout_host_ptr)
{
    constexpr float CORE_STEP   = 9.0f;
    constexpr float MEMORY_STEP = 0.08f;
    constexpr float PERCENT     = 100.0f;

    for (float& core_load : inout_host_ptr->core_vec)
    {
        const float chance = get_random(0.0f,
                                        PERCENT);

        walk(&core_load,
             CORE_STEP,
             PERCENT);

        // Now and then a core jumps to busy.
        if (chance < 0.2f)
        {
            core_load = PERCENT;
        }
    }

    walk          (&inout_host_ptr->committed_gb,
                   MEMORY_STEP,
                   inout_host_ptr->commit_limit_gb);
    walk          (&inout_host_ptr->physical_gb,
                   MEMORY_STEP,
                   inout_host_ptr->ram_gb);
    walk          (&inout_host_ptr->gpu_load,
                   CORE_STEP,
                   PERCENT);
    walk          (&inout_host_ptr->gpu_memory_gb,
                   MEMORY_STEP / 2.0f,
                   inout_host_ptr->gpu_total_gb);
    advance_bursts(&inout_host_ptr->disk_vec,
                   400.0f);
    advance_bursts(&inout_host_ptr->network_vec,
                   60.0f);
}

void PCStats::Device::Stats::MockStatsSource::advance_bursts(ValueVec*   inout_value_vec_ptr,
                                                             const float in_burst_size)
{
    for (float& value : *inout_value_vec_ptr)
    {
        const float chance = get_random(0.0f,
                                        1.0f);

        value *= 0.92f;

        if (chance < 0.02f)
        {
            value += get_random(0.0f,
                                in_burst_size);
        }
    }
}

float PCStats::Device::Stats::MockStatsSource::get_random(const float in_min,
                                                          const float in_max)
{
    // The low bits of such a generator repeat quickly.
    constexpr uint32_t N_DROPPED_BITS = 8;
    constexpr uint32_t N_STEPS        = 10000;

    // A linear congruential generator: the same data on every run.
    m_random_state = m_random_state * 1664525u + 1013904223u;

    {
        const float fraction = static_cast<float>( (m_random_state >> N_DROPPED_BITS) % N_STEPS) / static_cast<float>(N_STEPS);

        return in_min + (in_max - in_min) * fraction;
    }
}

bool PCStats::Device::Stats::MockStatsSource::is_present(const uint32_t in_host_index,
                                                         const uint32_t in_elapsed_ms)
{
    constexpr uint32_t LAPTOP_ARRIVAL_MS = 4000;
    constexpr uint32_t LAPTOP_CYCLE_MS   = 75000;
    constexpr uint32_t LAPTOP_STAY_MS    = 40000;
    constexpr uint32_t SERVER_ARRIVAL_MS = 8000;

    bool result = true;

    switch (in_host_index)
    {
        case 1:
        {
            result = in_elapsed_ms                                         >= LAPTOP_ARRIVAL_MS &&
                     (in_elapsed_ms - LAPTOP_ARRIVAL_MS) % LAPTOP_CYCLE_MS <  LAPTOP_STAY_MS;

            break;
        }

        case 2:
        {
            result = (in_elapsed_ms >= SERVER_ARRIVAL_MS);

            break;
        }

        default:
        {
            result = true;

            break;
        }
    }

    return result;
}

PCStats::Device::Stats::MockStatsSource::Host PCStats::Device::Stats::MockStatsSource::make_host(const uint32_t in_id,
                                                                                                 const char*    in_name_ptr,
                                                                                                 const uint32_t in_n_cores,
                                                                                                 const float    in_ram_gb,
                                                                                                 const float    in_gpu_memory_gb)
{
    const float commit_limit_gb = in_ram_gb * 1.5f;
    const bool  has_gpu         = (in_gpu_memory_gb > 0.0f);
    Host        result;

    result.commit_limit_gb = commit_limit_gb;
    result.committed_gb    = in_ram_gb * 0.6f;
    result.core_vec.assign(in_n_cores,
                           20.0f);
    result.disk_vec        = {0.0f, 0.0f};
    result.gpu_load        = 15.0f;
    result.gpu_memory_gb   = in_gpu_memory_gb * 0.3f;
    result.gpu_total_gb    = in_gpu_memory_gb;
    result.network_vec     = {0.0f, 0.0f};
    result.physical_gb     = in_ram_gb * 0.45f;
    result.ram_gb          = in_ram_gb;

    result.descriptor.id       = in_id;
    result.descriptor.name     = in_name_ptr;
    result.descriptor.stat_vec =
    {
        {{},                ID_CPU_CORES, StatKind::BARS,  100.0f,          "CPU cores",  "%"},
        {{""},              ID_CPU_TOTAL, StatKind::GRAPH, 100.0f,          "CPU total",  "%"},
        {{""},              ID_COMMITTED, StatKind::GRAPH, commit_limit_gb, "Committed",  "GB"},
        {{""},              ID_PHYSICAL,  StatKind::GRAPH, in_ram_gb,       "Physical",   "GB"},
        {{"Read", "Write"}, ID_DISK,      StatKind::GRAPH, 0.0f,            "Disk",       "MB/s"},
        {{"Down", "Up"},    ID_NETWORK,   StatKind::GRAPH, 0.0f,            "Network",    "MB/s"},
        {{"CPU", "GPU"},    ID_TEMPS,     StatKind::GRAPH, 100.0f,          "Temps",      "\xC2\xB0""C"},
        {{"CPU %", "MB"},   ID_PROCESSES, StatKind::TABLE, 0.0f,            "Processes",  ""}
    };

    if (has_gpu)
    {
        result.descriptor.stat_vec.push_back({{"CPU", "Case"}, ID_FANS,       StatKind::GRAPH, 0.0f,             "Fans",       "rpm"});
        result.descriptor.stat_vec.push_back({{""},            ID_GPU_LOAD,   StatKind::GRAPH, 100.0f,           "GPU load",   "%"});
        result.descriptor.stat_vec.push_back({{""},            ID_GPU_MEMORY, StatKind::GRAPH, in_gpu_memory_gb, "VRAM",       "GB"});
    }

    return result;
}

void PCStats::Device::Stats::MockStatsSource::poll(const uint32_t in_now_ms,
                                                   StatsUpdate*   out_update_ptr)
{
    constexpr uint32_t ANNOUNCE_INTERVAL_MS = 1000;
    constexpr uint32_t TABLE_INTERVAL_MS    = 1000;

    if (m_is_started == false)
    {
        m_is_started       = true;
        m_next_announce_ms = in_now_ms;
        m_next_sample_ms   = in_now_ms;
        m_next_table_ms    = in_now_ms;
        m_start_ms         = in_now_ms;
    }

    {
        const uint32_t elapsed_ms      = in_now_ms - m_start_ms;
        const bool     is_announce_due = (static_cast<int32_t>(in_now_ms - m_next_announce_ms) >= 0);
        const bool     is_sample_due   = (static_cast<int32_t>(in_now_ms - m_next_sample_ms)   >= 0);
        const bool     is_table_due    = (static_cast<int32_t>(in_now_ms - m_next_table_ms)    >= 0);

        for (uint32_t n_host = 0; n_host < m_host_vec.size(); n_host++)
        {
            const bool is_here = is_present(n_host,
                                            elapsed_ms);

            if (is_here)
            {
                Host& host = m_host_vec[n_host];

                if (is_announce_due)
                {
                    out_update_ptr->host_vec.push_back(host.descriptor);
                }

                if (is_sample_due)
                {
                    advance    (&host);
                    add_samples(host,
                                out_update_ptr);
                }

                if (is_table_due)
                {
                    add_process_table(host,
                                      out_update_ptr);
                }
            }
        }

        // A late call yields one batch: missed samples are not made up for.
        if (is_announce_due)
        {
            m_next_announce_ms = in_now_ms + ANNOUNCE_INTERVAL_MS;
        }

        if (is_sample_due)
        {
            m_next_sample_ms = in_now_ms + m_sample_interval_ms;
        }

        if (is_table_due)
        {
            m_next_table_ms = in_now_ms + TABLE_INTERVAL_MS;
        }
    }
}

void PCStats::Device::Stats::MockStatsSource::set_sample_rate(const uint32_t in_rate_hz)
{
    constexpr uint32_t MS_PER_S = 1000;

    m_sample_interval_ms = MS_PER_S / std::max<uint32_t>(in_rate_hz, 1);
}

void PCStats::Device::Stats::MockStatsSource::walk(float*      inout_value_ptr,
                                                   const float in_step,
                                                   const float in_max)
{
    const float change    = get_random(-in_step,
                                       in_step);
    const float new_value = *inout_value_ptr + change;

    *inout_value_ptr = std::clamp(new_value,
                                  0.0f,
                                  in_max);
}
