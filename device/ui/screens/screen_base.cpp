#include "screen_base.h"

void PCStats::Device::UI::Screens::ScreenBase::add_widget(UI::Widgets::WidgetBase* in_widget_ptr)
{
    m_widget_ptr_vec.push_back(in_widget_ptr);
}

void PCStats::Device::UI::Screens::ScreenBase::collect_changes(UI::Core::DirtyRegionList* inout_dirty_ptr)
{
    for (const UI::Core::Rect& invalid_rect : m_invalid_rect_vec)
    {
        inout_dirty_ptr->add(invalid_rect);
    }

    m_invalid_rect_vec.clear();
}

void PCStats::Device::UI::Screens::ScreenBase::draw(UI::Core::IPainter& in_painter) const
{
    draw_content(in_painter);

    for (const UI::Widgets::WidgetBase* widget_ptr : m_widget_ptr_vec)
    {
        if (widget_ptr->is_visible() )
        {
            widget_ptr->draw(in_painter);
        }
    }

    // Last, so that it covers the neighbouring widgets.
    if (m_active_widget_ptr != nullptr)
    {
        m_active_widget_ptr->draw_overlay(in_painter);
    }
}

void PCStats::Device::UI::Screens::ScreenBase::invalidate(const UI::Core::Rect& in_rect)
{
    m_invalid_rect_vec.push_back(in_rect);
}

void PCStats::Device::UI::Screens::ScreenBase::on_enter()
{
    if (m_active_widget_ptr != nullptr)
    {
        m_active_widget_ptr->release();

        m_active_widget_ptr = nullptr;
    }
}

void PCStats::Device::UI::Screens::ScreenBase::on_touch(const UI::Core::TouchEvent& in_event,
                                                        UI::Core::DirtyRegionList*  inout_dirty_ptr)
{
    if (in_event.phase == UI::Core::TouchPhase::PRESS)
    {
        on_enter();

        for (UI::Widgets::WidgetBase* widget_ptr : m_widget_ptr_vec)
        {
            if (widget_ptr->contains(in_event.position) )
            {
                m_active_widget_ptr = widget_ptr;

                break;
            }
        }
    }

    if (m_active_widget_ptr != nullptr)
    {
        const bool has_changed = m_active_widget_ptr->on_touch(in_event);

        if (has_changed)
        {
            const UI::Core::Rect redraw_rect = m_active_widget_ptr->get_redraw_rect();

            inout_dirty_ptr->add(redraw_rect);
        }

        if (in_event.phase == UI::Core::TouchPhase::RELEASE)
        {
            m_active_widget_ptr = nullptr;
        }
    }
}
