#pragma once

#include <cstdint>

#include "types.h"
#include "widget_base.h"

namespace PCStats::Device::UI::Widgets
{
    // A row of tabs, scrolled by dragging sideways when they do not all fit. A drag never selects a tab.
    class TabStrip : public WidgetBase
    {
    public:
        TabStrip(const UI::Core::Rect& in_bounds,
                 const IndexFunc&      in_on_selected_func);

        void draw    (UI::Core::IPainter&         in_painter) const override;
        bool on_touch(const UI::Core::TouchEvent& in_event)         override;
        void release ()                                             override;
        void set_tabs(const TabContentVec&        in_tab_vec);

    protected:
        void on_activated() override;

    private:
        int32_t find_tab             (const UI::Core::Point&      in_point)  const;
        int32_t get_max_scroll_offset()                                      const;
        bool    on_move              (const UI::Core::TouchEvent& in_event);
        bool    on_press             (const UI::Core::TouchEvent& in_event);
        bool    on_release           (const UI::Core::TouchEvent& in_event);

        bool            m_is_dragging        = false;
        bool            m_is_pressed_shown   = false;
        const IndexFunc m_on_selected_func;
        int32_t         m_press_offset       = 0;
        int32_t         m_press_x            = 0;
        // Negative: no tab is pressed.
        int32_t         m_pressed_tab        = -1;
        int32_t         m_scroll_offset      = 0;
        TabContentVec   m_tab_vec;
    };
}
