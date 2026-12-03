#pragma once

#include <memory>
#include <vector>

#include "widget_base.h"

namespace PCStats::Device::UI::Widgets
{
    // Items stacked in a window that is scrolled by dragging. A drag never activates an item.
    class ScrollList : public WidgetBase
    {
    public:
        explicit ScrollList(const UI::Core::Rect& in_bounds);

        // The list places the item; only the item's height is kept.
        void           add_item         (std::unique_ptr<WidgetBase> in_item_ptr);
        void           clear_items      ();
        void           draw             (UI::Core::IPainter&         in_painter) const override;
        UI::Core::Rect get_redraw_rect  ()                                       const override;
        int32_t        get_scroll_offset()                                       const;
        bool           on_touch         (const UI::Core::TouchEvent& in_event)   override;
        void           release          ()                                       override;

    protected:
        void on_activated() override;

    private:
        void    draw_scroll_indicator(UI::Core::IPainter&         in_painter) const;
        bool    forward_to_item      (const UI::Core::TouchEvent& in_event);
        int32_t get_content_height   ()                                       const;
        int32_t get_max_scroll_offset()                                       const;
        bool    on_drag              (const int32_t               in_y);
        bool    on_move              (const UI::Core::TouchEvent& in_event);
        bool    on_press             (const UI::Core::TouchEvent& in_event);
        void    place_items          ();
        bool    start_drag           (const int32_t               in_y);

        int32_t                                  m_drag_anchor_y    = 0;
        bool                                     m_is_dragging      = false;
        std::vector<std::unique_ptr<WidgetBase>> m_item_ptr_vec;
        int32_t                                  m_press_offset     = 0;
        int32_t                                  m_press_y          = 0;
        WidgetBase*                              m_pressed_item_ptr = nullptr;
        UI::Core::Rect                           m_redraw_rect;
        int32_t                                  m_scroll_offset    = 0;
    };
}
