#include "utils.h"

#include <algorithm>

bool PCStats::Device::UI::Core::Utils::contains(const Rect&  in_rect,
                                                const Point& in_point)
{
    const bool result = in_point.x >= in_rect.x                  &&
                        in_point.x <  in_rect.x + in_rect.width  &&
                        in_point.y >= in_rect.y                  &&
                        in_point.y <  in_rect.y + in_rect.height;

    return result;
}

PCStats::Device::UI::Core::Rect PCStats::Device::UI::Core::Utils::expand_rect(const Rect&   in_rect,
                                                                              const int32_t in_padding)
{
    Rect result;

    result.height = in_rect.height + 2 * in_padding;
    result.width  = in_rect.width  + 2 * in_padding;
    result.x      = in_rect.x      - in_padding;
    result.y      = in_rect.y      - in_padding;

    return result;
}

std::string PCStats::Device::UI::Core::Utils::fit_text(IPainter&          in_painter,
                                                       const std::string& in_text,
                                                       const FontSize     in_size,
                                                       const int32_t      in_max_width)
{
    static const char* const ELLIPSIS_PTR = "…";

    size_t      n_kept_bytes = in_text.size();
    std::string result       = in_text;
    int32_t     width        = 0;

    width = in_painter.get_text_width(result.c_str(),
                                      in_size);

    while (width        > in_max_width &&
           n_kept_bytes > 0)
    {
        // Drop one whole character: its continuation bytes, then its first byte.
        do
        {
            n_kept_bytes--;
        }
        while (n_kept_bytes                    >  0    &&
               (in_text[n_kept_bytes] & 0xC0)  == 0x80);

        result  = in_text.substr(0, n_kept_bytes);
        result += ELLIPSIS_PTR;

        width = in_painter.get_text_width(result.c_str(),
                                          in_size);
    }

    return result;
}

PCStats::Device::UI::Core::Rect PCStats::Device::UI::Core::Utils::get_bounding_rect(const Rect& in_first_rect,
                                                                                    const Rect& in_second_rect)
{
    const int32_t bottom = std::max(in_first_rect.y  + in_first_rect.height,
                                    in_second_rect.y + in_second_rect.height);
    const int32_t left   = std::min(in_first_rect.x,
                                    in_second_rect.x);
    const int32_t right  = std::max(in_first_rect.x  + in_first_rect.width,
                                    in_second_rect.x + in_second_rect.width);
    const int32_t top    = std::min(in_first_rect.y,
                                    in_second_rect.y);

    return make_rect(left,
                     top,
                     right  - left,
                     bottom - top);
}

PCStats::Device::UI::Core::Point PCStats::Device::UI::Core::Utils::get_center(const Rect& in_rect)
{
    Point result;

    result.x = in_rect.x + in_rect.width  / 2;
    result.y = in_rect.y + in_rect.height / 2;

    return result;
}

PCStats::Device::UI::Core::Rect PCStats::Device::UI::Core::Utils::get_intersection(const Rect& in_first_rect,
                                                                                   const Rect& in_second_rect)
{
    const int32_t bottom = std::min(in_first_rect.y  + in_first_rect.height,
                                    in_second_rect.y + in_second_rect.height);
    const int32_t left   = std::max(in_first_rect.x,
                                    in_second_rect.x);
    const int32_t right  = std::min(in_first_rect.x  + in_first_rect.width,
                                    in_second_rect.x + in_second_rect.width);
    const int32_t top    = std::max(in_first_rect.y,
                                    in_second_rect.y);

    const int32_t height = std::max<int32_t>(bottom - top,
                                             0);
    const int32_t width  = std::max<int32_t>(right - left,
                                             0);

    return make_rect(left,
                     top,
                     width,
                     height);
}

bool PCStats::Device::UI::Core::Utils::intersects(const Rect& in_first_rect,
                                                  const Rect& in_second_rect)
{
    const bool result = in_first_rect.x  < in_second_rect.x + in_second_rect.width  &&
                        in_second_rect.x < in_first_rect.x  + in_first_rect.width   &&
                        in_first_rect.y  < in_second_rect.y + in_second_rect.height &&
                        in_second_rect.y < in_first_rect.y  + in_first_rect.height;

    return result;
}

PCStats::Device::UI::Core::Point PCStats::Device::UI::Core::Utils::make_point(const int32_t in_x,
                                                                              const int32_t in_y)
{
    Point result;

    result.x = in_x;
    result.y = in_y;

    return result;
}

PCStats::Device::UI::Core::Rect PCStats::Device::UI::Core::Utils::make_rect(const int32_t in_x,
                                                                            const int32_t in_y,
                                                                            const int32_t in_width,
                                                                            const int32_t in_height)
{
    Rect result;

    result.height = in_height;
    result.width  = in_width;
    result.x      = in_x;
    result.y      = in_y;

    return result;
}
