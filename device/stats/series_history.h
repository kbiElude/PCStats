#pragma once

#include <cstdint>

#include "types.h"

namespace PCStats::Device::Stats
{
    // The past of one graph stat, as one column per slice of time for each span. A column holds the peak of its
    // slice; a slice without data is NaN, unless the silence was short.
    class SeriesHistory
    {
    public:
        static constexpr uint32_t N_COLUMNS = 220;
        static constexpr uint32_t N_SPANS   = 3;

        explicit SeriesHistory(const uint32_t in_n_channels);

        void     add           (const uint32_t  in_now_ms,
                                const ValueVec& in_value_vec);
        uint32_t get_n_channels()                               const;
        uint32_t get_n_columns (const GraphSpan in_span)        const;
        // Column 0 is the oldest.
        float get_value(const GraphSpan in_span,
                        const uint32_t  in_column,
                        const uint32_t  in_channel) const;

        static uint32_t get_column_duration_ms(const GraphSpan in_span);

    private:
        struct Ring
        {
            uint32_t last_slice_index = 0;
            uint32_t n_columns        = 0;
            uint32_t newest_column    = 0;
            ValueVec value_vec;
        };

        void append_column(const ValueVec& in_value_vec,
                           Ring*           inout_ring_ptr) const;

        const uint32_t m_n_channels;
        Ring           m_ring_array[N_SPANS];
    };
}
