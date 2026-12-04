#pragma once

#include <cstdint>

namespace PCStats::Device::Stats
{
    // How often the PCs sample and the board draws; separate, so that drawing less often loses no spikes.
    class StatsSettings
    {
    public:
        static constexpr uint32_t DEFAULT_RATE_HZ = 30;
        static constexpr uint32_t MAX_RATE_HZ     = 60;
        static constexpr uint32_t MIN_RATE_HZ     = 5;

        uint32_t get_draw_rate_hz  ()                          const;
        uint32_t get_sample_rate_hz()                          const;
        void     set_draw_rate_hz  (const uint32_t in_rate_hz);
        void     set_sample_rate_hz(const uint32_t in_rate_hz);

    private:
        static uint32_t clamp_rate(const uint32_t in_rate_hz);

        uint32_t m_draw_rate_hz   = DEFAULT_RATE_HZ;
        uint32_t m_sample_rate_hz = DEFAULT_RATE_HZ;
    };
}
