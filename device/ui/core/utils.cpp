#include "utils.h"

PCStats::Device::UI::Core::Point PCStats::Device::UI::Core::Utils::get_center(const Rect& in_rect)
{
    Point result;

    result.x = in_rect.x + in_rect.width  / 2;
    result.y = in_rect.y + in_rect.height / 2;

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
