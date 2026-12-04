#include "frame_pacer.h"

#include <algorithm>

namespace PCStats::Device::Stats
{
    static constexpr uint32_t MS_PER_S = 1000;
}

uint32_t PCStats::Device::Stats::FramePacer::get_achieved_rate_hz() const
{
    return m_achieved_rate_hz;
}

bool PCStats::Device::Stats::FramePacer::is_frame_due(const uint32_t in_now_ms)
{
    if (m_is_started == false)
    {
        m_is_started      = true;
        m_next_frame_ms   = in_now_ms;
        m_window_start_ms = in_now_ms;
    }

    const bool result = (static_cast<int32_t>(in_now_ms - m_next_frame_ms) >= 0);

    if (result)
    {
        m_n_window_frames++;
        m_next_frame_ms += m_interval_ms;

        // Too far behind: start over from now.
        if (static_cast<int32_t>(in_now_ms - m_next_frame_ms) >= 0)
        {
            m_next_frame_ms = in_now_ms + m_interval_ms;
        }
    }

    {
        const uint32_t window_ms = in_now_ms - m_window_start_ms;

        if (window_ms >= MS_PER_S)
        {
            m_achieved_rate_hz = (m_n_window_frames * MS_PER_S + window_ms / 2) / window_ms;
            m_n_window_frames  = 0;
            m_window_start_ms  = in_now_ms;
        }
    }

    return result;
}

void PCStats::Device::Stats::FramePacer::set_rate(const uint32_t in_rate_hz)
{
    m_interval_ms = MS_PER_S / std::max<uint32_t>(in_rate_hz, 1);
}
