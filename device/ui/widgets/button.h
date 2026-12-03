#pragma once

#include <string>

#include "types.h"
#include "widget_base.h"

namespace PCStats::Device::UI::Widgets
{
    // A labelled button; with a preview it also shows the label enlarged above itself while held.
    class Button : public WidgetBase
    {
    public:
        Button(const UI::Core::Rect& in_bounds,
               const int32_t         in_touch_padding,
               const char*           in_label_ptr,
               const ButtonStyle&    in_style,
               const ActionFunc&     in_on_activated_func);

        void           draw           (UI::Core::IPainter& in_painter) const override;
        void           draw_overlay   (UI::Core::IPainter& in_painter) const override;
        UI::Core::Rect get_redraw_rect()                               const override;
        void           set_label      (const char*         in_label_ptr);

    protected:
        void on_activated() override;

    private:
        UI::Core::Rect get_preview_rect() const;

        std::string       m_label;
        const ActionFunc  m_on_activated_func;
        const ButtonStyle m_style;
    };
}
