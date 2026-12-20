#include "series_history.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

PCStats::Device::Stats::SeriesHistory::SeriesHistory(const uint32_t in_n_channels,
                                                     const uint32_t in_n_columns)
    :m_n_channels(in_n_channels),
     m_n_columns (in_n_columns)
{
    for (Ring& ring : m_ring_array)
    {
        ring.value_vec.assign(in_n_columns * in_n_channels,
                              NAN);
    }
}

void PCStats::Device::Stats::SeriesHistory::add(const uint32_t            in_now_ms,
                                                const Protocol::ValueVec& in_value_vec)
{
    // Silence up to this long is bridged with the last value.
    constexpr uint32_t MAX_BRIDGED_MS = 1000;

    for (uint32_t n_span = 0; n_span < N_SPANS; n_span++)
    {
        const uint32_t column_ms   = get_column_duration_ms(static_cast<GraphSpan>(n_span) );
        const uint32_t slice_index = in_now_ms / column_ms;
        Ring&          ring        = m_ring_array[n_span];

        const bool is_same_slice = ring.n_columns        >  0           &&
                                   ring.last_slice_index == slice_index;

        if (is_same_slice)
        {
            for (uint32_t n_channel = 0; n_channel < m_n_channels; n_channel++)
            {
                float& peak = ring.value_vec[ring.newest_column * m_n_channels + n_channel];

                peak = std::fmax(peak,
                                 in_value_vec[n_channel]);
            }
        }
        else
        {
            if (ring.n_columns > 0)
            {
                const uint32_t     n_skipped  = slice_index - ring.last_slice_index - 1;
                const uint32_t     n_appended = std::min(n_skipped,
                                                         m_n_columns);
                const bool         is_bridged = (n_skipped < MAX_BRIDGED_MS / column_ms);
                Protocol::ValueVec filler_vec;

                filler_vec.assign(m_n_channels,
                                  NAN);

                if (is_bridged)
                {
                    const float* newest_ptr = &ring.value_vec[ring.newest_column * m_n_channels];

                    filler_vec.assign(newest_ptr,
                                      newest_ptr + m_n_channels);
                }

                for (uint32_t n_column = 0; n_column < n_appended; n_column++)
                {
                    append_column(filler_vec,
                                  &ring);
                }
            }

            append_column(in_value_vec,
                          &ring);

            ring.last_slice_index = slice_index;
        }
    }
}

void PCStats::Device::Stats::SeriesHistory::append_column(const Protocol::ValueVec& in_value_vec,
                                                          Ring*                     inout_ring_ptr) const
{
    inout_ring_ptr->newest_column = (inout_ring_ptr->n_columns == 0) ? 0
                                                                     : (inout_ring_ptr->newest_column + 1) % m_n_columns;
    inout_ring_ptr->n_columns     = std::min(inout_ring_ptr->n_columns + 1,
                                             m_n_columns);

    for (uint32_t n_channel = 0; n_channel < m_n_channels; n_channel++)
    {
        inout_ring_ptr->value_vec[inout_ring_ptr->newest_column * m_n_channels + n_channel] = in_value_vec[n_channel];
    }
}

uint32_t PCStats::Device::Stats::SeriesHistory::get_column_duration_ms(const GraphSpan in_span) const
{
    constexpr uint32_t FIVE_MINUTES_MS = 300000;
    constexpr uint32_t ONE_MINUTE_MS   = 60000;
    constexpr uint32_t TEN_SECONDS_MS  = 10000;

    uint32_t span_ms = 0;

    switch (in_span)
    {
        case GraphSpan::TEN_SECONDS:
        {
            span_ms = TEN_SECONDS_MS;

            break;
        }

        case GraphSpan::ONE_MINUTE:
        {
            span_ms = ONE_MINUTE_MS;

            break;
        }

        case GraphSpan::FIVE_MINUTES:
        {
            span_ms = FIVE_MINUTES_MS;

            break;
        }

        default:
        {
            ::abort();
        }
    }

    return span_ms / m_n_columns;
}

uint32_t PCStats::Device::Stats::SeriesHistory::get_n_channels() const
{
    return m_n_channels;
}

uint32_t PCStats::Device::Stats::SeriesHistory::get_n_columns(const GraphSpan in_span) const
{
    return m_ring_array[static_cast<uint32_t>(in_span)].n_columns;
}

float PCStats::Device::Stats::SeriesHistory::get_value(const GraphSpan in_span,
                                                       const uint32_t  in_column,
                                                       const uint32_t  in_channel) const
{
    const Ring&    ring        = m_ring_array[static_cast<uint32_t>(in_span)];
    const uint32_t ring_column = (ring.newest_column + m_n_columns - (ring.n_columns - 1 - in_column) ) % m_n_columns;

    return ring.value_vec[ring_column * m_n_channels + in_channel];
}
