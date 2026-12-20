#include "scroll_list.h"

#include <algorithm>
#include <cstdlib>

#include "../core/theme.h"
#include "../core/utils.h"

namespace PCStats::Device::UI::Widgets
{
    // How far a finger may wander before the touch becomes a scroll.
    static constexpr int32_t DRAG_THRESHOLD = 8;
}

PCStats::Device::UI::Widgets::ScrollList::ScrollList(const UI::Core::Rect& in_bounds)
    :WidgetBase   (in_bounds,
                   /* in_touch_padding */ 0),
     m_redraw_rect(in_bounds)
{
}

void PCStats::Device::UI::Widgets::ScrollList::add_item(std::unique_ptr<WidgetBase> in_item_ptr)
{
    m_item_ptr_vec.push_back(std::move(in_item_ptr) );

    place_items();
}

void PCStats::Device::UI::Widgets::ScrollList::clear_items()
{
    release();

    m_item_ptr_vec.clear();

    m_scroll_offset = 0;
}

void PCStats::Device::UI::Widgets::ScrollList::draw(UI::Core::IPainter& in_painter) const
{
    in_painter.set_clip(get_bounds() );

    for (const std::unique_ptr<WidgetBase>& item_ptr : m_item_ptr_vec)
    {
        const bool is_visible = UI::Core::Utils::intersects(item_ptr->get_bounds(),
                                                            get_bounds() );

        if (is_visible)
        {
            item_ptr->draw(in_painter);
        }
    }

    draw_scroll_indicator(in_painter);

    in_painter.clear_clip();
}

void PCStats::Device::UI::Widgets::ScrollList::draw_scroll_indicator(UI::Core::IPainter& in_painter) const
{
    constexpr int32_t RIGHT_GAP = 2;
    constexpr int32_t WIDTH     = 3;

    const int32_t max_offset = get_max_scroll_offset();

    if (max_offset > 0)
    {
        const UI::Core::Rect& bounds       = get_bounds();
        const int32_t         thumb_height = bounds.height * bounds.height / get_content_height();
        const int32_t         thumb_top_y  = bounds.y + (bounds.height - thumb_height) * m_scroll_offset / max_offset;

        const UI::Core::Rect thumb_rect = UI::Core::Utils::make_rect(bounds.x + bounds.width - WIDTH - RIGHT_GAP,
                                                                     thumb_top_y,
                                                                     WIDTH,
                                                                     thumb_height);

        in_painter.fill_rect(thumb_rect,
                             UI::Core::Theme::COLOR_TEXT_DIM);
    }
}

bool PCStats::Device::UI::Widgets::ScrollList::forward_to_item(const UI::Core::TouchEvent& in_event)
{
    bool result = false;

    if (m_pressed_item_ptr != nullptr)
    {
        // Read first: activating the item may replace the list's items.
        const UI::Core::Rect item_rect      = m_pressed_item_ptr->get_redraw_rect();
        const bool           is_inside_list = contains(in_event.position);

        if (is_inside_list)
        {
            result = m_pressed_item_ptr->on_touch(in_event);
        }
        else
        {
            // The hidden part of an item is not touchable.
            result = m_pressed_item_ptr->is_pressed();

            m_pressed_item_ptr->release();
        }

        if (result)
        {
            m_redraw_rect = item_rect;
        }
    }

    return result;
}

int32_t PCStats::Device::UI::Widgets::ScrollList::get_content_height() const
{
    int32_t result = 0;

    for (const std::unique_ptr<WidgetBase>& item_ptr : m_item_ptr_vec)
    {
        result += item_ptr->get_bounds().height;
    }

    return result;
}

int32_t PCStats::Device::UI::Widgets::ScrollList::get_max_scroll_offset() const
{
    return std::max<int32_t>(get_content_height() - get_bounds().height,
                             0);
}

PCStats::Device::UI::Core::Rect PCStats::Device::UI::Widgets::ScrollList::get_redraw_rect() const
{
    return m_redraw_rect;
}

int32_t PCStats::Device::UI::Widgets::ScrollList::get_scroll_offset() const
{
    return m_scroll_offset;
}

void PCStats::Device::UI::Widgets::ScrollList::on_activated()
{
    // Only the items are activated.
}

bool PCStats::Device::UI::Widgets::ScrollList::on_drag(const int32_t in_y)
{
    const int32_t max_offset    = get_max_scroll_offset();
    const int32_t wanted_offset = m_press_offset + m_drag_anchor_y - in_y;

    const int32_t new_offset = std::min(std::max<int32_t>(wanted_offset, 0),
                                        max_offset);
    const bool    result     = (new_offset != m_scroll_offset);

    if (result)
    {
        m_redraw_rect   = get_bounds();
        m_scroll_offset = new_offset;

        place_items();
    }

    return result;
}

bool PCStats::Device::UI::Widgets::ScrollList::on_move(const UI::Core::TouchEvent& in_event)
{
    const int32_t distance      = std::abs(in_event.position.y - m_press_y);
    bool          has_unpressed = false;
    bool          result        = false;

    if (m_is_dragging           == false          &&
        distance                >  DRAG_THRESHOLD)
    {
        const bool is_scrollable = (get_max_scroll_offset() > 0);

        if (is_scrollable)
        {
            has_unpressed = start_drag(in_event.position.y);
        }
    }

    if (m_is_dragging)
    {
        const bool has_scrolled = on_drag(in_event.position.y);

        result = has_unpressed ||
                 has_scrolled;
    }
    else
    {
        result = forward_to_item(in_event);
    }

    return result;
}

bool PCStats::Device::UI::Widgets::ScrollList::on_press(const UI::Core::TouchEvent& in_event)
{
    release();

    m_press_offset = m_scroll_offset;
    m_press_y      = in_event.position.y;

    for (const std::unique_ptr<WidgetBase>& item_ptr : m_item_ptr_vec)
    {
        const bool is_hit = item_ptr->contains(in_event.position);

        if (is_hit)
        {
            m_pressed_item_ptr = item_ptr.get();

            break;
        }
    }

    return forward_to_item(in_event);
}

bool PCStats::Device::UI::Widgets::ScrollList::on_touch(const UI::Core::TouchEvent& in_event)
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
            if (m_is_dragging == false)
            {
                result = forward_to_item(in_event);
            }

            m_is_dragging      = false;
            m_pressed_item_ptr = nullptr;

            break;
        }

        default:
        {
            ::abort();
        }
    }

    return result;
}

void PCStats::Device::UI::Widgets::ScrollList::place_items()
{
    int32_t top_y = get_bounds().y - m_scroll_offset;

    for (const std::unique_ptr<WidgetBase>& item_ptr : m_item_ptr_vec)
    {
        item_ptr->set_top(top_y);

        top_y += item_ptr->get_bounds().height;
    }
}

void PCStats::Device::UI::Widgets::ScrollList::release()
{
    if (m_pressed_item_ptr != nullptr)
    {
        m_pressed_item_ptr->release();

        m_pressed_item_ptr = nullptr;
    }

    m_is_dragging = false;
}

bool PCStats::Device::UI::Widgets::ScrollList::start_drag(const int32_t in_y)
{
    bool result = false;

    // Anchored at the threshold, so that the content neither jumps nor loses the rest of a fast flick.
    m_drag_anchor_y = (in_y > m_press_y) ? m_press_y + DRAG_THRESHOLD
                                         : m_press_y - DRAG_THRESHOLD;
    m_is_dragging   = true;

    if (m_pressed_item_ptr != nullptr)
    {
        result = m_pressed_item_ptr->is_pressed();

        m_pressed_item_ptr->release();

        m_pressed_item_ptr = nullptr;
    }

    if (result)
    {
        m_redraw_rect = get_bounds();
    }

    return result;
}
