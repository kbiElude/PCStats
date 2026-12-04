#pragma once

#include <cstdint>

#include "types.h"

namespace PCStats::Device::Stats
{
    // Combines the samples that arrive between two frames, so that no spike is lost.
    class SampleAggregator
    {
    public:
        void add(const ValueVec& in_value_vec);
        // False if nothing was added since the last reading.
        bool read_and_reset(ValueVec* out_average_vec_ptr,
                            ValueVec* out_peak_vec_ptr);
        void reset         ();

    private:
        uint32_t m_n_samples = 0;
        ValueVec m_peak_vec;
        ValueVec m_sum_vec;
    };
}
