#include "sample_aggregator.h"

#include <algorithm>

void PCStats::Device::Stats::SampleAggregator::add(const Protocol::ValueVec& in_value_vec)
{
    if (in_value_vec.size() != m_sum_vec.size() )
    {
        reset();
    }

    if (m_n_samples == 0)
    {
        m_peak_vec = in_value_vec;
        m_sum_vec  = in_value_vec;
    }
    else
    {
        for (size_t n_value = 0; n_value < in_value_vec.size(); n_value++)
        {
            const float value = in_value_vec[n_value];

            m_peak_vec[n_value]  = std::max(m_peak_vec[n_value],
                                            value);
            m_sum_vec [n_value] += value;
        }
    }

    m_n_samples++;
}

bool PCStats::Device::Stats::SampleAggregator::read_and_reset(Protocol::ValueVec* out_average_vec_ptr,
                                                              Protocol::ValueVec* out_peak_vec_ptr)
{
    const bool result = (m_n_samples > 0);

    if (result)
    {
        *out_average_vec_ptr = m_sum_vec;
        *out_peak_vec_ptr    = m_peak_vec;

        for (float& average : *out_average_vec_ptr)
        {
            average /= static_cast<float>(m_n_samples);
        }

        m_n_samples = 0;
    }

    return result;
}

void PCStats::Device::Stats::SampleAggregator::reset()
{
    m_n_samples = 0;
}
