#include "utils.h"

#include <cstdio>
#include <cstdlib>

std::string PCStats::Device::Stats::Utils::format_value(const float        in_value,
                                                        const std::string& in_unit)
{
    constexpr float WHOLE_FROM = 100.0f;

    const bool is_whole = in_unit  == "%"        ||
                          in_unit  == "rpm"      ||
                          in_value >= WHOLE_FROM;

    char        number_u8vec32[32] = {};
    std::string result;

    std::snprintf(number_u8vec32,
                  sizeof(number_u8vec32),
                  is_whole ? "%.0f"
                           : "%.1f",
                  static_cast<double>(in_value) );

    result = number_u8vec32;

    if (in_unit.empty() == false)
    {
        result += " " +
                  in_unit;
    }

    return result;
}

float PCStats::Device::Stats::Utils::get_nice_ceiling(const float in_value)
{
    constexpr float DECADE = 10.0f;

    float magnitude = 1.0f;
    float result    = 1.0f;

    while (magnitude * DECADE < in_value)
    {
        magnitude *= DECADE;
    }

    if (in_value > magnitude * 5.0f)
    {
        result = magnitude * DECADE;
    }
    else
    if (in_value > magnitude * 2.0f)
    {
        result = magnitude * 5.0f;
    }
    else
    if (in_value > magnitude)
    {
        result = magnitude * 2.0f;
    }
    else
    {
        result = magnitude;
    }

    return result;
}

const char* PCStats::Device::Stats::Utils::get_span_label(const GraphSpan in_span)
{
    const char* result_ptr = nullptr;

    switch (in_span)
    {
        case GraphSpan::TEN_SECONDS:
        {
            result_ptr = "10 s";

            break;
        }

        case GraphSpan::ONE_MINUTE:
        {
            result_ptr = "1 min";

            break;
        }

        case GraphSpan::FIVE_MINUTES:
        {
            result_ptr = "5 min";

            break;
        }

        default:
        {
            ::abort();
        }
    }

    return result_ptr;
}
