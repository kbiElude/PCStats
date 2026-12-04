#pragma once

#include <atomic>
#include <cstdint>

#include "stats/host_data_manager.h"
#include "stats/types.h"
#include "types.h"

namespace PCStats::Tests
{
    // Feeds the host data with one made-up PC: 16, 8 or 64 cores. The 8 core one comes and goes.
    class MockHostDataGenerator
    {
    public:
        MockHostDataGenerator(Device::Stats::HostDataManager& in_data_manager,
                              const MockHost                  in_host);

        void set_sample_rate(const uint32_t in_rate_hz);
        // Passes on what has come due; does not wait.
        void tick(const uint32_t in_now_ms);

    private:
        struct Host
        {
            float                    commit_limit_gb = 0.0f;
            float                    committed_gb    = 0.0f;
            Protocol::ValueVec       core_vec;
            Protocol::HostDescriptor descriptor;
            Protocol::ValueVec       disk_vec;
            float                    gpu_load        = 0.0f;
            float                    gpu_memory_gb   = 0.0f;
            // Zero: no graphics card.
            float                    gpu_total_gb    = 0.0f;
            Protocol::ValueVec       network_vec;
            float                    physical_gb     = 0.0f;
            float                    ram_gb          = 0.0f;
        };

        void  add_process_table();
        void  add_samples      ();
        void  advance          ();
        void  advance_bursts   (Protocol::ValueVec* inout_value_vec_ptr,
                                const float         in_burst_size);
        float get_random       (const float         in_min,
                                const float         in_max);
        bool  is_present       (const uint32_t      in_elapsed_ms) const;
        void  walk             (float*              inout_value_ptr,
                                const float         in_step,
                                const float         in_max);

        static Host make_host(const uint32_t in_id,
                              const char*    in_name_ptr,
                              const uint32_t in_n_cores,
                              const float    in_ram_gb,
                              const float    in_gpu_memory_gb);

        Device::Stats::HostDataManager& m_data_manager;
        Host                            m_host;
        const MockHost                  m_host_kind;
        bool                            m_is_started         = false;
        uint32_t                        m_next_announce_ms   = 0;
        uint32_t                        m_next_sample_ms     = 0;
        uint32_t                        m_next_table_ms      = 0;
        uint32_t                        m_random_state;
        // Set by another thread than the one ticking.
        std::atomic<uint32_t>           m_sample_interval_ms{33};
        uint32_t                        m_start_ms           = 0;
    };
}
