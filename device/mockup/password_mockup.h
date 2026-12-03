#pragma once

#include "../ui/screens/i_screen.h"

namespace PCStats::Device::Mockup
{
    class PasswordMockup : public UI::Screens::IScreen
    {
    public:
        void draw(UI::Core::IPainter& in_painter) const override;

    private:
        static void draw_field      (UI::Core::IPainter& in_painter);
        static void draw_header     (UI::Core::IPainter& in_painter);
        static void draw_key        (UI::Core::IPainter& in_painter,
                                     const char*         in_label_ptr,
                                     const int32_t       in_x,
                                     const int32_t       in_row,
                                     const int32_t       in_width,
                                     const uint32_t      in_fill_color);
        static void draw_key_preview(UI::Core::IPainter& in_painter);
        static void draw_keyboard   (UI::Core::IPainter& in_painter);
        static void draw_letter_row (UI::Core::IPainter& in_painter,
                                     const char*         in_letters_ptr,
                                     const int32_t       in_x,
                                     const int32_t       in_row);
    };
}
