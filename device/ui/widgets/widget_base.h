#pragma once

#include "../core/i_painter.h"
#include "../core/types.h"

namespace PCStats::Device::UI::Widgets
{
    // A touchable area: highlighted while the finger is on it, activated when released there.
    class WidgetBase
    {
    public:
        // The padding enlarges the touch area beyond the visible bounds.
        WidgetBase(const UI::Core::Rect& in_bounds,
                   const int32_t         in_touch_padding);
        virtual ~WidgetBase() = default;

        bool                   contains       (const UI::Core::Point& in_point)   const;
        virtual void           draw           (UI::Core::IPainter&    in_painter) const = 0;
        virtual void           draw_overlay   (UI::Core::IPainter&    in_painter) const;
        const UI::Core::Rect&  get_bounds     ()                                  const;
        virtual UI::Core::Rect get_redraw_rect()                                  const;
        bool                   is_enabled     ()                                  const;
        bool                   is_pressed     ()                                  const;
        bool                   is_visible     ()                                  const;
        // Only for touches that started on this widget. True if its appearance changed.
        virtual bool on_touch(const UI::Core::TouchEvent& in_event);
        virtual void release ();
        // A disabled widget takes no touches.
        void set_enabled(const bool    in_is_enabled);
        void set_top    (const int32_t in_top_y);
        // A hidden widget is not drawn and takes no touches.
        void set_visible(const bool in_is_visible);

    protected:
        virtual void on_activated() = 0;

    private:
        UI::Core::Rect m_bounds;
        bool           m_is_enabled    = true;
        bool           m_is_pressed    = false;
        bool           m_is_visible    = true;
        const int32_t  m_touch_padding;
    };
}
