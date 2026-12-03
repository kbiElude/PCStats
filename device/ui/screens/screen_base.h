#pragma once

#include <vector>

#include "../widgets/widget_base.h"
#include "i_screen.h"

namespace PCStats::Device::UI::Screens
{
    // A screen made of widgets: a touch belongs to the widget it started on until the finger lifts.
    class ScreenBase : public IScreen
    {
    public:
        void collect_changes(UI::Core::DirtyRegionList*  inout_dirty_ptr)  override;
        void draw           (UI::Core::IPainter&         in_painter) const override;
        void on_enter       ()                                             override;
        void on_touch       (const UI::Core::TouchEvent& in_event,
                             UI::Core::DirtyRegionList*  inout_dirty_ptr)  override;

    protected:
        // The widget is not owned and must live as long as the screen.
        void add_widget(UI::Widgets::WidgetBase* in_widget_ptr);
        // Everything below the widgets.
        virtual void draw_content(UI::Core::IPainter& in_painter) const = 0;
        // Records an area to be redrawn.
        void invalidate(const UI::Core::Rect& in_rect);

    private:
        UI::Widgets::WidgetBase*              m_active_widget_ptr = nullptr;
        std::vector<UI::Core::Rect>           m_invalid_rect_vec;
        std::vector<UI::Widgets::WidgetBase*> m_widget_ptr_vec;
    };
}
