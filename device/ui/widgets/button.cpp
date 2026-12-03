#include "button.h"

#include <algorithm>

#include "../core/theme.h"
#include "../core/utils.h"

PCStats::Device::UI::Widgets::Button::Button(const UI::Core::Rect& in_bounds,
                                             const int32_t         in_touch_padding,
                                             const char*           in_label_ptr,
                                             const ButtonStyle&    in_style,
                                             const ActionFunc&     in_on_activated_func)
    :WidgetBase         (in_bounds,
                         in_touch_padding),
     m_label            (in_label_ptr),
     m_on_activated_func(in_on_activated_func),
     m_style            (in_style)
{
}

void PCStats::Device::UI::Widgets::Button::draw(UI::Core::IPainter& in_painter) const
{
    const UI::Core::Point center     = UI::Core::Utils::get_center(get_bounds() );
    uint32_t              fill_color = is_pressed() ? m_style.pressed_fill_color
                                                    : m_style.fill_color;
    uint32_t              text_color = m_style.text_color;

    if (is_enabled() == false)
    {
        fill_color = UI::Core::Theme::COLOR_SURFACE;
        text_color = UI::Core::Theme::COLOR_TEXT_DIM;
    }

    in_painter.fill_round_rect(get_bounds(),
                               UI::Core::Theme::CORNER_RADIUS,
                               fill_color);
    in_painter.draw_text      (m_label.c_str(),
                               center,
                               m_style.label_size,
                               UI::Core::TextAlign::CENTER,
                               text_color);
}

void PCStats::Device::UI::Widgets::Button::draw_overlay(UI::Core::IPainter& in_painter) const
{
    if (m_style.has_preview &&
        is_pressed() )
    {
        const UI::Core::Rect  preview_rect = get_preview_rect();
        const UI::Core::Point center       = UI::Core::Utils::get_center(preview_rect);

        in_painter.fill_round_rect(preview_rect,
                                   UI::Core::Theme::CORNER_RADIUS,
                                   UI::Core::Theme::COLOR_ACCENT);
        in_painter.draw_text      (m_label.c_str(),
                                   center,
                                   UI::Core::FontSize::TITLE,
                                   UI::Core::TextAlign::CENTER,
                                   UI::Core::Theme::COLOR_ON_ACCENT);
    }
}

PCStats::Device::UI::Core::Rect PCStats::Device::UI::Widgets::Button::get_preview_rect() const
{
    constexpr int32_t GAP    = 2;
    constexpr int32_t HEIGHT = 44;
    constexpr int32_t WIDTH  = 48;

    const UI::Core::Point center = UI::Core::Utils::get_center(get_bounds() );

    const int32_t left_x = std::max<int32_t>(0,
                                             std::min<int32_t>(center.x - WIDTH / 2,
                                                               UI::Core::Theme::SCREEN_WIDTH - WIDTH) );

    return UI::Core::Utils::make_rect(left_x,
                                      get_bounds().y - HEIGHT - GAP,
                                      WIDTH,
                                      HEIGHT);
}

PCStats::Device::UI::Core::Rect PCStats::Device::UI::Widgets::Button::get_redraw_rect() const
{
    UI::Core::Rect result = get_bounds();

    if (m_style.has_preview)
    {
        const UI::Core::Rect preview_rect = get_preview_rect();

        result = UI::Core::Utils::get_bounding_rect(result,
                                                    preview_rect);
    }

    return result;
}

void PCStats::Device::UI::Widgets::Button::on_activated()
{
    m_on_activated_func();
}

void PCStats::Device::UI::Widgets::Button::set_label(const char* in_label_ptr)
{
    m_label = in_label_ptr;
}
