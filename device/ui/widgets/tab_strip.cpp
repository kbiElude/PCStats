#include "tab_strip.h"

#include <algorithm>
#include <cstdlib>

#include "../core/theme.h"
#include "../core/utils.h"

namespace PCStats::Device::UI::Widgets
{
    // How far a finger may wander before the touch becomes a scroll.
    static constexpr int32_t DRAG_THRESHOLD = 8;
    static constexpr int32_t TAB_GAP        = 2;
    static constexpr int32_t TAB_WIDTH      = 84;
    static constexpr int32_t TAB_PITCH      = TAB_WIDTH + TAB_GAP;
}

PCStats::Device::UI::Widgets::TabStrip::TabStrip(const UI::Core::Rect& in_bounds,
                                                 const IndexFunc&      in_on_selected_func)
    :WidgetBase        (in_bounds,
                        /* in_touch_padding */ 0),
     m_on_selected_func(in_on_selected_func)
{
}

void PCStats::Device::UI::Widgets::TabStrip::draw(UI::Core::IPainter& in_painter) const
{
    constexpr int32_t LABEL_PADDING = 6;

    const UI::Core::Rect& bounds = get_bounds();

    in_painter.set_clip(bounds);

    for (int32_t n_tab = 0; n_tab < static_cast<int32_t>(m_tab_vec.size() ); n_tab++)
    {
        const TabContent&    tab      = m_tab_vec[n_tab];
        const UI::Core::Rect tab_rect = UI::Core::Utils::make_rect(bounds.x + n_tab * TAB_PITCH - m_scroll_offset,
                                                                   bounds.y,
                                                                   TAB_WIDTH,
                                                                   bounds.height);

        const bool is_shown = UI::Core::Utils::intersects(tab_rect,
                                                          bounds);

        if (is_shown)
        {
            const bool is_pressed = m_is_pressed_shown &&
                                    n_tab == m_pressed_tab;

            uint32_t fill_color = UI::Core::Theme::COLOR_SURFACE;
            uint32_t text_color = UI::Core::Theme::COLOR_TEXT;

            if (tab.is_stale)
            {
                text_color = UI::Core::Theme::COLOR_TEXT_DIM;
            }

            if (tab.is_selected)
            {
                fill_color = tab.is_stale ? UI::Core::Theme::COLOR_SURFACE_RAISED
                                          : UI::Core::Theme::COLOR_ACCENT;
                text_color = tab.is_stale ? UI::Core::Theme::COLOR_TEXT_DIM
                                          : UI::Core::Theme::COLOR_ON_ACCENT;
            }

            if (is_pressed)
            {
                fill_color = UI::Core::Theme::COLOR_SURFACE_PRESSED;
                text_color = UI::Core::Theme::COLOR_TEXT;
            }

            const UI::Core::Point center     = UI::Core::Utils::get_center(tab_rect);
            const std::string     shown_name = UI::Core::Utils::fit_text  (in_painter,
                                                                           tab.label,
                                                                           UI::Core::FontSize::SMALL,
                                                                           TAB_WIDTH - 2 * LABEL_PADDING);

            in_painter.fill_round_rect(tab_rect,
                                       UI::Core::Theme::CORNER_RADIUS,
                                       fill_color);
            in_painter.draw_text      (shown_name.c_str(),
                                       center,
                                       UI::Core::FontSize::SMALL,
                                       UI::Core::TextAlign::CENTER,
                                       text_color);
        }
    }

    in_painter.clear_clip();
}

int32_t PCStats::Device::UI::Widgets::TabStrip::find_tab(const UI::Core::Point& in_point) const
{
    const bool is_inside = contains(in_point);
    int32_t    result    = -1;

    if (is_inside)
    {
        const int32_t content_x = in_point.x - get_bounds().x + m_scroll_offset;
        const int32_t n_tab     = content_x / TAB_PITCH;

        if (n_tab < static_cast<int32_t>(m_tab_vec.size() ) )
        {
            result = n_tab;
        }
    }

    return result;
}

int32_t PCStats::Device::UI::Widgets::TabStrip::get_max_scroll_offset() const
{
    const int32_t content_width = static_cast<int32_t>(m_tab_vec.size() ) * TAB_PITCH - TAB_GAP;

    return std::max<int32_t>(content_width - get_bounds().width,
                             0);
}

void PCStats::Device::UI::Widgets::TabStrip::on_activated()
{
    // Tabs are selected in on_release().
}

bool PCStats::Device::UI::Widgets::TabStrip::on_move(const UI::Core::TouchEvent& in_event)
{
    const int32_t distance   = std::abs(in_event.position.x - m_press_x);
    const int32_t max_offset = get_max_scroll_offset();
    bool          result     = false;

    if (distance   > DRAG_THRESHOLD &&
        max_offset > 0)
    {
        m_is_dragging = true;
    }

    if (m_is_dragging)
    {
        const int32_t wanted_offset = m_press_offset + m_press_x - in_event.position.x;
        const int32_t new_offset    = std::min(std::max<int32_t>(wanted_offset, 0),
                                               max_offset);

        result = new_offset != m_scroll_offset ||
                 m_is_pressed_shown;

        m_is_pressed_shown = false;
        m_scroll_offset    = new_offset;
    }
    else
    {
        const int32_t n_tab    = find_tab(in_event.position);
        const bool    is_shown = (n_tab == m_pressed_tab);

        result             = (is_shown != m_is_pressed_shown);
        m_is_pressed_shown = is_shown;
    }

    return result;
}

bool PCStats::Device::UI::Widgets::TabStrip::on_press(const UI::Core::TouchEvent& in_event)
{
    release();

    m_press_offset     = m_scroll_offset;
    m_press_x          = in_event.position.x;
    m_pressed_tab      = find_tab(in_event.position);
    m_is_pressed_shown = (m_pressed_tab >= 0);

    return m_is_pressed_shown;
}

bool PCStats::Device::UI::Widgets::TabStrip::on_release(const UI::Core::TouchEvent& in_event)
{
    const int32_t n_pressed_tab  = m_pressed_tab;
    const int32_t n_released_tab = find_tab(in_event.position);
    const bool    result         = m_is_pressed_shown;

    const bool is_selection = m_is_dragging  == false         &&
                              n_pressed_tab  >= 0             &&
                              n_released_tab == n_pressed_tab;

    release();

    if (is_selection)
    {
        m_on_selected_func(static_cast<uint32_t>(n_pressed_tab) );
    }

    return result;
}

bool PCStats::Device::UI::Widgets::TabStrip::on_touch(const UI::Core::TouchEvent& in_event)
{
    bool result = false;

    switch (in_event.phase)
    {
        case UI::Core::TouchPhase::MOVE:
        {
            result = on_move(in_event);

            break;
        }

        case UI::Core::TouchPhase::PRESS:
        {
            result = on_press(in_event);

            break;
        }

        case UI::Core::TouchPhase::RELEASE:
        {
            result = on_release(in_event);

            break;
        }

        default:
        {
            ::abort();
        }
    }

    return result;
}

void PCStats::Device::UI::Widgets::TabStrip::release()
{
    m_is_dragging      = false;
    m_is_pressed_shown = false;
    m_pressed_tab      = -1;
}

void PCStats::Device::UI::Widgets::TabStrip::set_tabs(const TabContentVec& in_tab_vec)
{
    // A press would land on another tab if their number changed.
    if (in_tab_vec.size() != m_tab_vec.size() )
    {
        release();
    }

    m_tab_vec       = in_tab_vec;
    m_scroll_offset = std::min(m_scroll_offset,
                               get_max_scroll_offset() );
}
