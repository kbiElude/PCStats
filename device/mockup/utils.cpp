#include "utils.h"

#include "../ui/core/theme.h"
#include "../ui/core/utils.h"

void PCStats::Device::Mockup::Utils::draw_button(UI::Core::IPainter&      in_painter,
                                                 const UI::Core::Rect&    in_rect,
                                                 const char*              in_label_ptr,
                                                 const UI::Core::FontSize in_size,
                                                 const uint32_t           in_fill_color,
                                                 const uint32_t           in_text_color)
{
    const UI::Core::Point center = UI::Core::Utils::get_center(in_rect);

    in_painter.fill_round_rect(in_rect,
                               UI::Core::Theme::CORNER_RADIUS,
                               in_fill_color);
    in_painter.draw_text      (in_label_ptr,
                               center,
                               in_size,
                               UI::Core::TextAlign::CENTER,
                               in_text_color);
}
