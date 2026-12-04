#pragma once

#include <string>

#include "i_painter.h"
#include "types.h"

namespace PCStats::Device::UI::Core::Utils
{
    bool        contains         (const Rect&        in_rect,
                                  const Point&       in_point);
    Rect        expand_rect      (const Rect&        in_rect,
                                  const int32_t      in_padding);
    // Shortens UTF-8 text, marking the cut with an ellipsis, until it is no wider than allowed.
    std::string fit_text         (IPainter&          in_painter,
                                  const std::string& in_text,
                                  const FontSize     in_size,
                                  const int32_t      in_max_width);
    Rect        get_bounding_rect(const Rect&        in_first_rect,
                                  const Rect&        in_second_rect);
    Point       get_center       (const Rect&        in_rect);
    // Empty if they do not intersect.
    Rect        get_intersection (const Rect&        in_first_rect,
                                  const Rect&        in_second_rect);
    bool        intersects       (const Rect&        in_first_rect,
                                  const Rect&        in_second_rect);
    Point       make_point       (const int32_t      in_x,
                                  const int32_t      in_y);
    Rect        make_rect        (const int32_t      in_x,
                                  const int32_t      in_y,
                                  const int32_t      in_width,
                                  const int32_t      in_height);
}
