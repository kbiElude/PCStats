#pragma once

#include "types.h"

namespace PCStats::Device::UI::Core::Utils
{
    bool  contains         (const Rect&   in_rect,
                            const Point&  in_point);
    Rect  expand_rect      (const Rect&   in_rect,
                            const int32_t in_padding);
    Rect  get_bounding_rect(const Rect&   in_first_rect,
                            const Rect&   in_second_rect);
    Point get_center       (const Rect&   in_rect);
    bool  intersects       (const Rect&   in_first_rect,
                            const Rect&   in_second_rect);
    Point make_point       (const int32_t in_x,
                            const int32_t in_y);
    Rect  make_rect        (const int32_t in_x,
                            const int32_t in_y,
                            const int32_t in_width,
                            const int32_t in_height);
}
