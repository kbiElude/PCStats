#pragma once

#include <memory>
#include <vector>

#include "../ui/screens/screen_base.h"
#include "../ui/widgets/button.h"

namespace PCStats::Device::Mockup
{
    class PasswordMockup : public UI::Screens::ScreenBase
    {
    public:
        PasswordMockup(const UI::Widgets::ActionFunc& in_on_back_func,
                       const UI::Widgets::ActionFunc& in_on_join_func);

    protected:
        void draw_content(UI::Core::IPainter& in_painter) const override;

    private:
        void add_button    (const UI::Core::Rect&           in_rect,
                            const int32_t                   in_touch_padding,
                            const char*                     in_label_ptr,
                            const UI::Widgets::ButtonStyle& in_style,
                            const UI::Widgets::ActionFunc&  in_on_activated_func);
        void add_header    (const UI::Widgets::ActionFunc&  in_on_back_func,
                            const UI::Widgets::ActionFunc&  in_on_join_func);
        void add_key       (const char*                     in_label_ptr,
                            const int32_t                   in_x,
                            const int32_t                   in_row,
                            const int32_t                   in_width,
                            const uint32_t                  in_fill_color,
                            const uint32_t                  in_pressed_fill_color);
        void add_keyboard  ();
        void add_letter_row(const char*                     in_letters_ptr,
                            const int32_t                   in_x,
                            const int32_t                   in_row);

        std::vector<std::unique_ptr<UI::Widgets::Button>> m_button_ptr_vec;
    };
}
