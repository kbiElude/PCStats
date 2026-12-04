#include "stats_settings.h"

#include <algorithm>

uint32_t PCStats::Device::Stats::StatsSettings::clamp_rate(const uint32_t in_rate_hz)
{
    return std::clamp(in_rate_hz,
                      MIN_RATE_HZ + 0,
                      MAX_RATE_HZ + 0);
}

uint32_t PCStats::Device::Stats::StatsSettings::get_draw_rate_hz() const
{
    return m_draw_rate_hz;
}

uint32_t PCStats::Device::Stats::StatsSettings::get_sample_rate_hz() const
{
    return m_sample_rate_hz;
}

void PCStats::Device::Stats::StatsSettings::set_draw_rate_hz(const uint32_t in_rate_hz)
{
    m_draw_rate_hz = clamp_rate(in_rate_hz);
}

void PCStats::Device::Stats::StatsSettings::set_sample_rate_hz(const uint32_t in_rate_hz)
{
    m_sample_rate_hz = clamp_rate(in_rate_hz);
}
