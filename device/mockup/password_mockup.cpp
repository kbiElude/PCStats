#include "password_mockup.h"

#include <cstring>

#include "../ui/core/theme.h"
#include "../ui/core/utils.h"

PCStats::Device::Mockup::PasswordMockup::PasswordMockup(const UI::Widgets::ActionFunc& in_on_back_func,
                                                        const UI::Widgets::ActionFunc& in_on_join_func)
{
    add_header  (in_on_back_func,
                 in_on_join_func);
    add_keyboard();
}

void PCStats::Device::Mockup::PasswordMockup::add_button(const UI::Core::Rect&           in_rect,
                                                         const int32_t                   in_touch_padding,
                                                         const char*                     in_label_ptr,
                                                         const UI::Widgets::ButtonStyle& in_style,
                                                         const UI::Widgets::ActionFunc&  in_on_activated_func)
{
    m_button_ptr_vec.emplace_back(new UI::Widgets::Button(in_rect,
                                                          in_touch_padding,
                                                          in_label_ptr,
                                                          in_style,
                                                          in_on_activated_func) );

    add_widget(m_button_ptr_vec.back().get() );
}

void PCStats::Device::Mockup::PasswordMockup::add_header(const UI::Widgets::ActionFunc& in_on_back_func,
                                                         const UI::Widgets::ActionFunc& in_on_join_func)
{
    constexpr int32_t TOUCH_PADDING = 4;

    const UI::Core::Rect back_rect = UI::Core::Utils::make_rect(4,
                                                                3,
                                                                64,
                                                                32);
    const UI::Core::Rect join_rect = UI::Core::Utils::make_rect(252,
                                                                3,
                                                                64,
                                                                32);
    const UI::Core::Rect show_rect = UI::Core::Utils::make_rect(252,
                                                                40,
                                                                64,
                                                                40);

    const UI::Widgets::ButtonStyle join_style =
    {
        UI::Core::Theme::COLOR_ACCENT,
        /* has_preview */ false,
        UI::Core::FontSize::SMALL,
        UI::Core::Theme::COLOR_ACCENT_PRESSED,
        UI::Core::Theme::COLOR_ON_ACCENT
    };
    const UI::Widgets::ButtonStyle plain_style =
    {
        UI::Core::Theme::COLOR_SURFACE_RAISED,
        /* has_preview */ false,
        UI::Core::FontSize::SMALL,
        UI::Core::Theme::COLOR_SURFACE_RAISED_PRESSED,
        UI::Core::Theme::COLOR_TEXT
    };

    // Revealing the password comes with the real field.
    const UI::Widgets::ActionFunc on_show_func = [] {};

    add_button(back_rect,
               TOUCH_PADDING,
               "Back",
               plain_style,
               in_on_back_func);
    add_button(join_rect,
               TOUCH_PADDING,
               "Join",
               join_style,
               in_on_join_func);
    add_button(show_rect,
               /* in_touch_padding */ 0,
               "Show",
               plain_style,
               on_show_func);
}

void PCStats::Device::Mockup::PasswordMockup::add_key(const char*    in_label_ptr,
                                                      const int32_t  in_x,
                                                      const int32_t  in_row,
                                                      const int32_t  in_width,
                                                      const uint32_t in_fill_color,
                                                      const uint32_t in_pressed_fill_color)
{
    constexpr int32_t KEY_HEIGHT     = 36;
    constexpr int32_t KEY_PITCH_Y    = 39;
    constexpr int32_t KEYBOARD_TOP_Y = 85;
    // Covers the gaps between keys.
    constexpr int32_t TOUCH_PADDING  = 2;

    const bool           is_character_key = (std::strlen(in_label_ptr) == 1);
    const UI::Core::Rect key_rect         = UI::Core::Utils::make_rect(in_x,
                                                                       KEYBOARD_TOP_Y + KEY_PITCH_Y * in_row,
                                                                       in_width,
                                                                       KEY_HEIGHT);

    const UI::Widgets::ButtonStyle key_style =
    {
        in_fill_color,
        is_character_key,
        is_character_key ? UI::Core::FontSize::BODY
                         : UI::Core::FontSize::SMALL,
        in_pressed_fill_color,
        UI::Core::Theme::COLOR_TEXT
    };

    // Typing comes with the real keyboard.
    const UI::Widgets::ActionFunc on_key_func = [] {};

    add_button(key_rect,
               TOUCH_PADDING,
               in_label_ptr,
               key_style,
               on_key_func);
}

void PCStats::Device::Mockup::PasswordMockup::add_keyboard()
{
    constexpr int32_t SIDE_KEY_WIDTH    = 45;
    constexpr int32_t SPACE_KEY_WIDTH   = 253;
    constexpr int32_t SYMBOLS_KEY_WIDTH = 61;

    add_letter_row("qwertyuiop",
                   1,
                   0);
    add_letter_row("asdfghjkl",
                   17,
                   1);
    add_letter_row("zxcvbnm",
                   49,
                   2);

    add_key("Shift",
            1,
            2,
            SIDE_KEY_WIDTH,
            UI::Core::Theme::COLOR_SURFACE_RAISED,
            UI::Core::Theme::COLOR_SURFACE_RAISED_PRESSED);
    add_key("Del",
            274,
            2,
            SIDE_KEY_WIDTH,
            UI::Core::Theme::COLOR_SURFACE_RAISED,
            UI::Core::Theme::COLOR_SURFACE_RAISED_PRESSED);
    add_key("?123",
            1,
            3,
            SYMBOLS_KEY_WIDTH,
            UI::Core::Theme::COLOR_SURFACE_RAISED,
            UI::Core::Theme::COLOR_SURFACE_RAISED_PRESSED);
    add_key("space",
            65,
            3,
            SPACE_KEY_WIDTH,
            UI::Core::Theme::COLOR_SURFACE,
            UI::Core::Theme::COLOR_SURFACE_PRESSED);
}

void PCStats::Device::Mockup::PasswordMockup::add_letter_row(const char*   in_letters_ptr,
                                                             const int32_t in_x,
                                                             const int32_t in_row)
{
    constexpr int32_t KEY_PITCH_X = 32;
    constexpr int32_t KEY_WIDTH   = 30;

    int32_t x = in_x;

    for (const char* letter_ptr = in_letters_ptr; *letter_ptr != '\0'; letter_ptr++)
    {
        const char label_u8vec2[2] = {*letter_ptr, '\0'};

        add_key(label_u8vec2,
                x,
                in_row,
                KEY_WIDTH,
                UI::Core::Theme::COLOR_SURFACE,
                UI::Core::Theme::COLOR_SURFACE_PRESSED);

        x += KEY_PITCH_X;
    }
}

void PCStats::Device::Mockup::PasswordMockup::draw_content(UI::Core::IPainter& in_painter) const
{
    static const char* const TEXT_PTR = "•••••••••";

    const UI::Core::Rect  field_rect   = UI::Core::Utils::make_rect (4,
                                                                     40,
                                                                     244,
                                                                     40);
    const UI::Core::Point text_anchor  = UI::Core::Utils::make_point(16,
                                                                     60);
    const UI::Core::Point title_anchor = UI::Core::Utils::make_point(UI::Core::Theme::SCREEN_WIDTH / 2,
                                                                     19);

    int32_t text_width = 0;

    in_painter.draw_text      ("HomeNet",
                               title_anchor,
                               UI::Core::FontSize::BODY,
                               UI::Core::TextAlign::CENTER,
                               UI::Core::Theme::COLOR_TEXT);
    in_painter.fill_round_rect(field_rect,
                               UI::Core::Theme::CORNER_RADIUS,
                               UI::Core::Theme::COLOR_SURFACE);
    in_painter.draw_text      (TEXT_PTR,
                               text_anchor,
                               UI::Core::FontSize::BODY,
                               UI::Core::TextAlign::LEFT,
                               UI::Core::Theme::COLOR_TEXT);

    text_width = in_painter.get_text_width(TEXT_PTR,
                                           UI::Core::FontSize::BODY);

    {
        const UI::Core::Rect cursor_rect = UI::Core::Utils::make_rect(text_anchor.x + text_width + 2,
                                                                      49,
                                                                      2,
                                                                      22);

        in_painter.fill_rect(cursor_rect,
                             UI::Core::Theme::COLOR_ACCENT);
    }
}
