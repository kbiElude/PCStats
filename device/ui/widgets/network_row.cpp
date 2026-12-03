#include "network_row.h"

#include "../core/theme.h"
#include "../core/utils.h"

PCStats::Device::UI::Widgets::NetworkRow::NetworkRow(const int32_t            in_top_y,
                                                     const NetworkRowContent& in_content,
                                                     const ActionFunc&        in_on_activated_func)
    :WidgetBase         (UI::Core::Utils::make_rect(0,
                                                    in_top_y,
                                                    UI::Core::Theme::SCREEN_WIDTH,
                                                    UI::Core::Theme::LIST_ROW_HEIGHT),
                         /* in_touch_padding */ 0),
     m_content          (in_content),
     m_on_activated_func(in_on_activated_func)
{
}

void PCStats::Device::UI::Widgets::NetworkRow::draw(UI::Core::IPainter& in_painter) const
{
    // Ends short of the lock.
    constexpr int32_t MAX_NAME_WIDTH = 228;

    const uint32_t        background_color = is_pressed() ? UI::Core::Theme::COLOR_SURFACE_RAISED
                                                          : UI::Core::Theme::COLOR_BACKGROUND;
    const UI::Core::Point center           = UI::Core::Utils::get_center(get_bounds() );

    const UI::Core::Point name_anchor    = UI::Core::Utils::make_point(UI::Core::Theme::MARGIN,
                                                                       center.y);
    const UI::Core::Rect  separator_rect = UI::Core::Utils::make_rect (UI::Core::Theme::MARGIN,
                                                                       get_bounds().y,
                                                                       UI::Core::Theme::SCREEN_WIDTH - 2 * UI::Core::Theme::MARGIN,
                                                                       1);

    const std::string shown_name = UI::Core::Utils::fit_text(in_painter,
                                                             m_content.name,
                                                             UI::Core::FontSize::BODY,
                                                             MAX_NAME_WIDTH);

    in_painter.fill_rect(get_bounds(),
                         background_color);
    in_painter.fill_rect(separator_rect,
                         UI::Core::Theme::COLOR_SURFACE_RAISED);
    in_painter.draw_text(shown_name.c_str(),
                         name_anchor,
                         UI::Core::FontSize::BODY,
                         UI::Core::TextAlign::LEFT,
                         UI::Core::Theme::COLOR_TEXT);

    if (m_content.is_secured)
    {
        draw_lock(in_painter,
                  background_color);
    }

    draw_signal_bars(in_painter);
}

void PCStats::Device::UI::Widgets::NetworkRow::draw_lock(UI::Core::IPainter& in_painter,
                                                         const uint32_t      in_background_color) const
{
    constexpr int32_t LEFT_X = 254;

    const UI::Core::Point center = UI::Core::Utils::get_center(get_bounds() );

    const UI::Core::Rect body_rect    = UI::Core::Utils::make_rect(LEFT_X,
                                                                   center.y - 1,
                                                                   12,
                                                                   9);
    const UI::Core::Rect hole_rect    = UI::Core::Utils::make_rect(LEFT_X + 4,
                                                                   center.y - 6,
                                                                   4,
                                                                   6);
    const UI::Core::Rect shackle_rect = UI::Core::Utils::make_rect(LEFT_X + 2,
                                                                   center.y - 8,
                                                                   8,
                                                                   10);

    in_painter.fill_round_rect(shackle_rect,
                               4,
                               UI::Core::Theme::COLOR_TEXT_DIM);
    in_painter.fill_rect      (hole_rect,
                               in_background_color);
    in_painter.fill_round_rect(body_rect,
                               2,
                               UI::Core::Theme::COLOR_TEXT_DIM);
}

void PCStats::Device::UI::Widgets::NetworkRow::draw_signal_bars(UI::Core::IPainter& in_painter) const
{
    constexpr int32_t  BAR_PITCH     = 6;
    constexpr int32_t  BAR_STEP      = 4;
    constexpr int32_t  BAR_WIDTH     = 4;
    constexpr int32_t  BOTTOM_OFFSET = 8;
    constexpr int32_t  LEFT_X        = 282;
    constexpr uint32_t N_ALL_BARS    = 4;

    const UI::Core::Point center = UI::Core::Utils::get_center(get_bounds() );

    for (uint32_t n_bar = 0; n_bar < N_ALL_BARS; n_bar++)
    {
        // An empty bar must stay visible on a pressed row.
        const uint32_t empty_color = is_pressed() ? UI::Core::Theme::COLOR_SURFACE_RAISED_PRESSED
                                                  : UI::Core::Theme::COLOR_SURFACE_RAISED;
        const int32_t  height      = BAR_STEP * static_cast<int32_t>(n_bar + 1);
        const int32_t  x           = LEFT_X + BAR_PITCH * static_cast<int32_t>(n_bar);

        const uint32_t       color    = (n_bar < m_content.n_signal_bars) ? UI::Core::Theme::COLOR_TEXT
                                                                          : empty_color;
        const UI::Core::Rect bar_rect = UI::Core::Utils::make_rect       (x,
                                                                          center.y + BOTTOM_OFFSET - height,
                                                                          BAR_WIDTH,
                                                                          height);

        in_painter.fill_rect(bar_rect,
                             color);
    }
}

void PCStats::Device::UI::Widgets::NetworkRow::on_activated()
{
    m_on_activated_func();
}
