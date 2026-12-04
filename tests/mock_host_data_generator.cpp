#include "mock_host_data_generator.h"

#include <algorithm>
#include <cstdlib>

namespace Protocol = PCStats::Protocol;

namespace PCStats::Tests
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

PCStats::Tests::MockHostDataGenerator::MockHostDataGenerator(Device::Stats::HostDataManager& in_data_manager,
                                                             const MockHost                  in_host)
    :m_data_manager(in_data_manager),
     m_host_kind   (in_host),
     m_random_state(static_cast<uint32_t>(in_host) + 1)
{
    constexpr uint32_t N_DESKTOP_CORES = 16;
    constexpr uint32_t N_LAPTOP_CORES  = 8;
    constexpr uint32_t N_SERVER_CORES  = 64;

    const uint32_t host_id = static_cast<uint32_t>(in_host) + 1;

    switch (in_host)
    {
        case MockHost::DESKTOP:
        {
            m_host = make_host(host_id,
                               "DESKTOP",
                               N_DESKTOP_CORES,
                               32.0f,
                               12.0f);

            break;
        }

        case MockHost::LAPTOP:
        {
            m_host = make_host(host_id,
                               "LAPTOP",
                               N_LAPTOP_CORES,
                               16.0f,
                               4.0f);

            break;
        }

        case MockHost::SERVER:
        {
            // No graphics card, so it offers fewer stats.
            m_host = make_host(host_id,
                               "SERVER",
                               N_SERVER_CORES,
                               128.0f,
                               0.0f);

            break;
        }

        default:
        {
            abort();
        }
    }
}

void PCStats::Tests::MockHostDataGenerator::add_process_table()
{
    static const char* const NAME_PTR_ARRAY[] = {"chrome", "devenv", "cl", "explorer", "Discord", "System", "python", "Code"};

    constexpr float MAX_MEMORY_MB = 2400.0f;

    Protocol::StatSample sample;
    float                cpu_share = 40.0f;

    sample.host_id = m_host.descriptor.id;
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

    m_data_manager.add_sample(sample);
}

void PCStats::Tests::MockHostDataGenerator::add_samples()
{
    float core_sum = 0.0f;

    for (const float core_load : m_host.core_vec)
    {
        core_sum += core_load;
    }

    {
        const float total_load = core_sum / static_cast<float>(m_host.core_vec.size() );

        const auto add_func = [this](const uint32_t in_stat_id, const Protocol::ValueVec& in_value_vec)
        {
            Protocol::StatSample sample;

            sample.host_id   = m_host.descriptor.id;
            sample.stat_id   = in_stat_id;
            sample.value_vec = in_value_vec;

            m_data_manager.add_sample(sample);
        };

        add_func(ID_CPU_CORES,
                 m_host.core_vec);
        add_func(ID_CPU_TOTAL,
                 {total_load});
        add_func(ID_COMMITTED,
                 {m_host.committed_gb});
        add_func(ID_PHYSICAL,
                 {m_host.physical_gb});
        add_func(ID_DISK,
                 m_host.disk_vec);
        add_func(ID_NETWORK,
                 m_host.network_vec);
        add_func(ID_TEMPS,
                 {35.0f + total_load * 0.5f, 32.0f + m_host.gpu_load * 0.45f});

        if (m_host.gpu_total_gb > 0.0f)
        {
            add_func(ID_FANS,
                     {600.0f + total_load * 14.0f, 500.0f + total_load * 6.0f});
            add_func(ID_GPU_LOAD,
                     {m_host.gpu_load});
            add_func(ID_GPU_MEMORY,
                     {m_host.gpu_memory_gb});
        }
    }
}

void PCStats::Tests::MockHostDataGenerator::advance()
{
    constexpr float CORE_STEP   = 9.0f;
    constexpr float MEMORY_STEP = 0.08f;
    constexpr float PERCENT     = 100.0f;

    for (float& core_load : m_host.core_vec)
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

    walk          (&m_host.committed_gb,
                   MEMORY_STEP,
                   m_host.commit_limit_gb);
    walk          (&m_host.physical_gb,
                   MEMORY_STEP,
                   m_host.ram_gb);
    walk          (&m_host.gpu_load,
                   CORE_STEP,
                   PERCENT);
    walk          (&m_host.gpu_memory_gb,
                   MEMORY_STEP / 2.0f,
                   m_host.gpu_total_gb);
    advance_bursts(&m_host.disk_vec,
                   400.0f);
    advance_bursts(&m_host.network_vec,
                   60.0f);
}

void PCStats::Tests::MockHostDataGenerator::advance_bursts(Protocol::ValueVec* inout_value_vec_ptr,
                                                                const float         in_burst_size)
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

float PCStats::Tests::MockHostDataGenerator::get_random(const float in_min,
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

bool PCStats::Tests::MockHostDataGenerator::is_present(const uint32_t in_elapsed_ms) const
{
    constexpr uint32_t LAPTOP_ARRIVAL_MS = 4000;
    constexpr uint32_t LAPTOP_CYCLE_MS   = 75000;
    constexpr uint32_t LAPTOP_STAY_MS    = 40000;
    constexpr uint32_t SERVER_ARRIVAL_MS = 8000;

    bool result = true;

    switch (m_host_kind)
    {
        case MockHost::DESKTOP:
        {
            result = true;

            break;
        }

        case MockHost::LAPTOP:
        {
            result = in_elapsed_ms                                         >= LAPTOP_ARRIVAL_MS &&
                     (in_elapsed_ms - LAPTOP_ARRIVAL_MS) % LAPTOP_CYCLE_MS <  LAPTOP_STAY_MS;

            break;
        }

        case MockHost::SERVER:
        {
            result = (in_elapsed_ms >= SERVER_ARRIVAL_MS);

            break;
        }

        default:
        {
            abort();
        }
    }

    return result;
}

PCStats::Tests::MockHostDataGenerator::Host PCStats::Tests::MockHostDataGenerator::make_host(const uint32_t in_id,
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
        {{},                ID_CPU_CORES, Protocol::StatKind::BARS,  100.0f,          "CPU cores",  "%"},
        {{""},              ID_CPU_TOTAL, Protocol::StatKind::GRAPH, 100.0f,          "CPU total",  "%"},
        {{""},              ID_COMMITTED, Protocol::StatKind::GRAPH, commit_limit_gb, "Committed",  "GB"},
        {{""},              ID_PHYSICAL,  Protocol::StatKind::GRAPH, in_ram_gb,       "Physical",   "GB"},
        {{"Read", "Write"}, ID_DISK,      Protocol::StatKind::GRAPH, 0.0f,            "Disk",       "MB/s"},
        {{"Down", "Up"},    ID_NETWORK,   Protocol::StatKind::GRAPH, 0.0f,            "Network",    "MB/s"},
        {{"CPU", "GPU"},    ID_TEMPS,     Protocol::StatKind::GRAPH, 100.0f,          "Temps",      "\xC2\xB0""C"},
        {{"CPU %", "MB"},   ID_PROCESSES, Protocol::StatKind::TABLE, 0.0f,            "Processes",  ""}
    };

    if (has_gpu)
    {
        result.descriptor.stat_vec.push_back({{"CPU", "Case"}, ID_FANS,       Protocol::StatKind::GRAPH, 0.0f,             "Fans",       "rpm"});
        result.descriptor.stat_vec.push_back({{""},            ID_GPU_LOAD,   Protocol::StatKind::GRAPH, 100.0f,           "GPU load",   "%"});
        result.descriptor.stat_vec.push_back({{""},            ID_GPU_MEMORY, Protocol::StatKind::GRAPH, in_gpu_memory_gb, "VRAM",       "GB"});
    }

    return result;
}

void PCStats::Tests::MockHostDataGenerator::set_sample_rate(const uint32_t in_rate_hz)
{
    constexpr uint32_t MS_PER_S = 1000;

    m_sample_interval_ms = MS_PER_S / std::max<uint32_t>(in_rate_hz, 1);
}

void PCStats::Tests::MockHostDataGenerator::tick(const uint32_t in_now_ms)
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
        const bool     is_here         = is_present(elapsed_ms);
        const bool     is_announce_due = (static_cast<int32_t>(in_now_ms - m_next_announce_ms) >= 0);
        const bool     is_sample_due   = (static_cast<int32_t>(in_now_ms - m_next_sample_ms)   >= 0);
        const bool     is_table_due    = (static_cast<int32_t>(in_now_ms - m_next_table_ms)    >= 0);

        // A late call yields one batch: missed samples are not made up for.
        if (is_announce_due)
        {
            m_next_announce_ms = in_now_ms + ANNOUNCE_INTERVAL_MS;

            if (is_here)
            {
                m_data_manager.announce_host(m_host.descriptor);
            }
        }

        if (is_sample_due)
        {
            m_next_sample_ms = in_now_ms + m_sample_interval_ms;

            if (is_here)
            {
                advance    ();
                add_samples();
            }
        }

        if (is_table_due)
        {
            m_next_table_ms = in_now_ms + TABLE_INTERVAL_MS;

            if (is_here)
            {
                add_process_table();
            }
        }
    }
}

void PCStats::Tests::MockHostDataGenerator::walk(float*      inout_value_ptr,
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
