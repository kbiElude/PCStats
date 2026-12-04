#pragma once

#include <cstdint>

namespace PCStats::Device::Stats
{
    // Says when the next frame is due. A frame that is missed is skipped, not made up for.
    class FramePacer
    {
    public:
        // Over the last second.
        uint32_t get_achieved_rate_hz()                          const;
        bool     is_frame_due        (const uint32_t in_now_ms);
        void     set_rate            (const uint32_t in_rate_hz);

    private:
        uint32_t m_achieved_rate_hz = 0;
        uint32_t m_interval_ms      = 33;
        bool     m_is_started       = false;
        uint32_t m_n_window_frames  = 0;
        uint32_t m_next_frame_ms    = 0;
        uint32_t m_window_start_ms  = 0;
    };
}
