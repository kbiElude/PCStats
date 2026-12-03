#pragma once

#include "types.h"

namespace PCStats::Device::UI::Core::Utils
{
    Point get_center(const Rect&   in_rect);
    Point make_point(const int32_t in_x,
                     const int32_t in_y);
    Rect  make_rect (const int32_t in_x,
                     const int32_t in_y,
                     const int32_t in_width,
                     const int32_t in_height);
}
