#include "stat_list_item.h"

#include "../core/theme.h"
#include "../core/utils.h"

PCStats::Device::UI::Widgets::StatListItem::StatListItem(const UI::Core::Rect& in_bounds,
                                                         const std::string&    in_name,
                                                         const ActionFunc&     in_on_activated_func)
    :WidgetBase         (in_bounds,
                         /* in_touch_padding */ 0),
     m_name             (in_name),
     m_on_activated_func(in_on_activated_func)
{
}

void PCStats::Device::UI::Widgets::StatListItem::draw(UI::Core::IPainter& in_painter) const
{
    constexpr int32_t MARKER_WIDTH = 3;
    constexpr int32_t TEXT_END_GAP = 5;
    constexpr int32_t TEXT_X       = 7;

    const UI::Core::Rect& bounds   = get_bounds();
    const int32_t         center_y = UI::Core::Utils::get_center(bounds).y;

    const UI::Core::Rect  marker_rect = UI::Core::Utils::make_rect (bounds.x,
                                                                    bounds.y,
                                                                    MARKER_WIDTH,
                                                                    bounds.height);
    const UI::Core::Point name_anchor = UI::Core::Utils::make_point(bounds.x + TEXT_X,
                                                                    center_y);
    const std::string     shown_name  = UI::Core::Utils::fit_text  (in_painter,
                                                                    m_name,
                                                                    UI::Core::FontSize::SMALL,
                                                                    bounds.width - TEXT_X - TEXT_END_GAP);

    uint32_t fill_color = UI::Core::Theme::COLOR_BACKGROUND;

    if (m_is_selected)
    {
        fill_color = UI::Core::Theme::COLOR_SURFACE_RAISED;
    }

    if (is_pressed() )
    {
        fill_color = UI::Core::Theme::COLOR_SURFACE_PRESSED;
    }

    in_painter.fill_rect(bounds,
                         fill_color);

    if (m_is_selected)
    {
        in_painter.fill_rect(marker_rect,
                             UI::Core::Theme::COLOR_ACCENT);
    }

    in_painter.draw_text(shown_name.c_str(),
                         name_anchor,
                         UI::Core::FontSize::SMALL,
                         UI::Core::TextAlign::LEFT,
                         m_is_selected ? UI::Core::Theme::COLOR_TEXT
                                       : UI::Core::Theme::COLOR_TEXT_DIM);
}

void PCStats::Device::UI::Widgets::StatListItem::on_activated()
{
    m_on_activated_func();
}

void PCStats::Device::UI::Widgets::StatListItem::set_selected(const bool in_is_selected)
{
    m_is_selected = in_is_selected;
}
