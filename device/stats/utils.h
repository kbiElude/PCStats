#pragma once

#include <string>

#include "types.h"

namespace PCStats::Device::Stats::Utils
{
    // With fewer decimals the larger the value; percentages have none.
    std::string format_value    (const float        in_value,
                                 const std::string& in_unit);
    // The next 1, 2 or 5 times a power of ten; at least 1.
    float       get_nice_ceiling(const float        in_value);
    const char* get_span_label  (const GraphSpan    in_span);
}
