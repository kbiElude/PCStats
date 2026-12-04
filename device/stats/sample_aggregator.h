#pragma once

#include <cstdint>

#include "types.h"

namespace PCStats::Device::Stats
{
    // Combines the samples that arrive between two frames, so that no spike is lost.
    class SampleAggregator
    {
    public:
        void add  (const ValueVec& in_value_vec);
        void reset();
        // False if nothing was added since the last call.
        bool take(ValueVec* out_average_vec_ptr,
                  ValueVec* out_peak_vec_ptr);

    private:
        uint32_t m_n_samples = 0;
        ValueVec m_peak_vec;
        ValueVec m_sum_vec;
    };
}
