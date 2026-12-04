#pragma once

#include <cstdint>
#include <vector>

#include "i_stats_source.h"
#include "types.h"

namespace PCStats::Device::Stats
{
    // Made-up PCs with 16, 8 and 64 cores; the second comes and goes.
    class MockStatsSource : public IStatsSource
    {
    public:
        MockStatsSource();

        void poll           (const uint32_t in_now_ms,
                             StatsUpdate*   out_update_ptr) override;
        void set_sample_rate(const uint32_t in_rate_hz)     override;

    private:
        struct Host
        {
            float          commit_limit_gb = 0.0f;
            float          committed_gb    = 0.0f;
            ValueVec       core_vec;
            HostDescriptor descriptor;
            ValueVec       disk_vec;
            float          gpu_load        = 0.0f;
            float          gpu_memory_gb   = 0.0f;
            // Zero: no graphics card.
            float          gpu_total_gb    = 0.0f;
            ValueVec       network_vec;
            float          physical_gb     = 0.0f;
            float          ram_gb          = 0.0f;
        };

        void     add_samples      (const Host&    in_host,
                                   StatsUpdate*   out_update_ptr)  const;
        void     add_process_table(const Host&    in_host,
                                   StatsUpdate*   out_update_ptr);
        void     advance          (Host*          inout_host_ptr);
        void     advance_bursts   (ValueVec*      inout_value_vec_ptr,
                                   const float    in_burst_size);
        float    get_random       (const float    in_min,
                                   const float    in_max);
        void     walk             (float*         inout_value_ptr,
                                   const float    in_step,
                                   const float    in_max);

        static bool is_present (const uint32_t in_host_index,
                                const uint32_t in_elapsed_ms);
        static Host make_host  (const uint32_t    in_id,
                                const char*       in_name_ptr,
                                const uint32_t    in_n_cores,
                                const float       in_ram_gb,
                                const float       in_gpu_memory_gb);

        std::vector<Host> m_host_vec;
        bool              m_is_started          = false;
        uint32_t          m_next_announce_ms    = 0;
        uint32_t          m_next_sample_ms      = 0;
        uint32_t          m_next_table_ms       = 0;
        uint32_t          m_random_state        = 1;
        uint32_t          m_sample_interval_ms  = 33;
        uint32_t          m_start_ms            = 0;
    };
}
