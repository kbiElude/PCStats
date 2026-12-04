#pragma once

#include <cstdint>

#include "types.h"

namespace PCStats::Device::Stats
{
    // Combines the samples that arrive between two frames, so that no spike is lost.
    class SampleAggregator
    {
    public:
        void add(const Protocol::ValueVec& in_value_vec);
        // False if nothing was added since the last reading.
        bool read_and_reset(Protocol::ValueVec* out_average_vec_ptr,
                            Protocol::ValueVec* out_peak_vec_ptr);
        void reset         ();

    private:
        uint32_t m_n_samples = 0;
        Protocol::ValueVec m_peak_vec;
        Protocol::ValueVec m_sum_vec;
    };
}
