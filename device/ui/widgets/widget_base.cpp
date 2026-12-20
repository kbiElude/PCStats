#include "widget_base.h"

#include <cstdlib>

#include "../core/utils.h"

PCStats::Device::UI::Widgets::WidgetBase::WidgetBase(const UI::Core::Rect& in_bounds,
                                                     const int32_t         in_touch_padding)
    :m_bounds       (in_bounds),
     m_touch_padding(in_touch_padding)
{
}

bool PCStats::Device::UI::Widgets::WidgetBase::contains(const UI::Core::Point& in_point) const
{
    const UI::Core::Rect touch_rect = UI::Core::Utils::expand_rect(m_bounds,
                                                                   m_touch_padding);

    const bool is_inside = UI::Core::Utils::contains(touch_rect,
                                                     in_point);

    return m_is_enabled &&
           m_is_visible &&
           is_inside;
}

void PCStats::Device::UI::Widgets::WidgetBase::draw_overlay(UI::Core::IPainter&) const
{
}

const PCStats::Device::UI::Core::Rect& PCStats::Device::UI::Widgets::WidgetBase::get_bounds() const
{
    return m_bounds;
}

PCStats::Device::UI::Core::Rect PCStats::Device::UI::Widgets::WidgetBase::get_redraw_rect() const
{
    return m_bounds;
}

bool PCStats::Device::UI::Widgets::WidgetBase::is_enabled() const
{
    return m_is_enabled;
}

bool PCStats::Device::UI::Widgets::WidgetBase::is_pressed() const
{
    return m_is_pressed;
}

bool PCStats::Device::UI::Widgets::WidgetBase::is_visible() const
{
    return m_is_visible;
}

bool PCStats::Device::UI::Widgets::WidgetBase::on_touch(const UI::Core::TouchEvent& in_event)
{
    const bool is_inside    = contains(in_event.position);
    bool       is_activated = false;
    const bool was_pressed  = m_is_pressed;
    bool       result       = false;

    switch (in_event.phase)
    {
        case UI::Core::TouchPhase::MOVE:
        case UI::Core::TouchPhase::PRESS:
        {
            m_is_pressed = is_inside;

            break;
        }

        case UI::Core::TouchPhase::RELEASE:
        {
            is_activated = was_pressed &&
                           is_inside;
            m_is_pressed = false;

            break;
        }

        default:
        {
            ::abort();
        }
    }

    result = (m_is_pressed != was_pressed);

    if (is_activated)
    {
        on_activated();
    }

    return result;
}

void PCStats::Device::UI::Widgets::WidgetBase::release()
{
    m_is_pressed = false;
}

void PCStats::Device::UI::Widgets::WidgetBase::set_enabled(const bool in_is_enabled)
{
    m_is_enabled = in_is_enabled;

    if (in_is_enabled == false)
    {
        m_is_pressed = false;
    }
}

void PCStats::Device::UI::Widgets::WidgetBase::set_top(const int32_t in_top_y)
{
    m_bounds.y = in_top_y;
}

void PCStats::Device::UI::Widgets::WidgetBase::set_visible(const bool in_is_visible)
{
    m_is_visible = in_is_visible;

    if (in_is_visible == false)
    {
        m_is_pressed = false;
    }
}
