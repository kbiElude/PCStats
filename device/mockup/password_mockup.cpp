#include "password_mockup.h"

#include <cstring>

#include "../ui/core/theme.h"
#include "../ui/core/utils.h"
#include "utils.h"

namespace PCStats::Device::Mockup
{
    static constexpr int32_t KEY_HEIGHT     = 36;
    static constexpr int32_t KEY_PITCH_X    = 32;
    static constexpr int32_t KEY_PITCH_Y    = 39;
    static constexpr int32_t KEY_WIDTH      = 30;
    static constexpr int32_t KEYBOARD_TOP_Y = 85;
}

void PCStats::Device::Mockup::PasswordMockup::draw(UI::Core::IPainter& in_painter) const
{
    draw_header     (in_painter);
    draw_field      (in_painter);
    draw_keyboard   (in_painter);
    draw_key_preview(in_painter);
}

void PCStats::Device::Mockup::PasswordMockup::draw_field(UI::Core::IPainter& in_painter)
{
    static const char* const TEXT_PTR = "••••••••k";

    const UI::Core::Rect  field_rect  = UI::Core::Utils::make_rect (4,
                                                                    40,
                                                                    244,
                                                                    40);
    const UI::Core::Rect  show_rect   = UI::Core::Utils::make_rect (252,
                                                                    40,
                                                                    64,
                                                                    40);
    const UI::Core::Point text_anchor = UI::Core::Utils::make_point(16,
                                                                    60);
    int32_t               text_width  = 0;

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

    Utils::draw_button(in_painter,
                       show_rect,
                       "Show",
                       UI::Core::FontSize::SMALL,
                       UI::Core::Theme::COLOR_SURFACE_RAISED,
                       UI::Core::Theme::COLOR_TEXT);
}

void PCStats::Device::Mockup::PasswordMockup::draw_header(UI::Core::IPainter& in_painter)
{
    const UI::Core::Rect  back_rect    = UI::Core::Utils::make_rect (4,
                                                                     3,
                                                                     64,
                                                                     32);
    const UI::Core::Rect  join_rect    = UI::Core::Utils::make_rect (252,
                                                                     3,
                                                                     64,
                                                                     32);
    const UI::Core::Point title_anchor = UI::Core::Utils::make_point(UI::Core::Theme::SCREEN_WIDTH / 2,
                                                                     19);

    Utils::draw_button  (in_painter,
                         back_rect,
                         "Back",
                         UI::Core::FontSize::SMALL,
                         UI::Core::Theme::COLOR_SURFACE_RAISED,
                         UI::Core::Theme::COLOR_TEXT);
    in_painter.draw_text("HomeNet",
                         title_anchor,
                         UI::Core::FontSize::BODY,
                         UI::Core::TextAlign::CENTER,
                         UI::Core::Theme::COLOR_TEXT);
    Utils::draw_button  (in_painter,
                         join_rect,
                         "Join",
                         UI::Core::FontSize::SMALL,
                         UI::Core::Theme::COLOR_ACCENT,
                         UI::Core::Theme::COLOR_ON_ACCENT);
}

void PCStats::Device::Mockup::PasswordMockup::draw_key(UI::Core::IPainter& in_painter,
                                                       const char*         in_label_ptr,
                                                       const int32_t       in_x,
                                                       const int32_t       in_row,
                                                       const int32_t       in_width,
                                                       const uint32_t      in_fill_color)
{
    const bool               is_single_character = (std::strlen(in_label_ptr) == 1);
    const UI::Core::Rect     key_rect            = UI::Core::Utils::make_rect(in_x,
                                                                              KEYBOARD_TOP_Y + KEY_PITCH_Y * in_row,
                                                                              in_width,
                                                                              KEY_HEIGHT);

    const UI::Core::FontSize size = is_single_character ? UI::Core::FontSize::BODY
                                                        : UI::Core::FontSize::SMALL;

    Utils::draw_button(in_painter,
                       key_rect,
                       in_label_ptr,
                       size,
                       in_fill_color,
                       UI::Core::Theme::COLOR_TEXT);
}

void PCStats::Device::Mockup::PasswordMockup::draw_key_preview(UI::Core::IPainter& in_painter)
{
    // Shown as if "k" (second row, eighth key) were held down.
    const UI::Core::Rect preview_rect = UI::Core::Utils::make_rect(232,
                                                                   73,
                                                                   48,
                                                                   49);

    Utils::draw_button(in_painter,
                       preview_rect,
                       "k",
                       UI::Core::FontSize::TITLE,
                       UI::Core::Theme::COLOR_ACCENT,
                       UI::Core::Theme::COLOR_ON_ACCENT);
}

void PCStats::Device::Mockup::PasswordMockup::draw_keyboard(UI::Core::IPainter& in_painter)
{
    constexpr int32_t SIDE_KEY_WIDTH    = 45;
    constexpr int32_t SPACE_KEY_WIDTH   = 253;
    constexpr int32_t SYMBOLS_KEY_WIDTH = 61;

    draw_letter_row(in_painter,
                    "qwertyuiop",
                    1,
                    0);
    draw_letter_row(in_painter,
                    "asdfghjkl",
                    17,
                    1);
    draw_letter_row(in_painter,
                    "zxcvbnm",
                    49,
                    2);

    draw_key(in_painter,
             "Shift",
             1,
             2,
             SIDE_KEY_WIDTH,
             UI::Core::Theme::COLOR_SURFACE_RAISED);
    draw_key(in_painter,
             "Del",
             274,
             2,
             SIDE_KEY_WIDTH,
             UI::Core::Theme::COLOR_SURFACE_RAISED);
    draw_key(in_painter,
             "?123",
             1,
             3,
             SYMBOLS_KEY_WIDTH,
             UI::Core::Theme::COLOR_SURFACE_RAISED);
    draw_key(in_painter,
             "space",
             65,
             3,
             SPACE_KEY_WIDTH,
             UI::Core::Theme::COLOR_SURFACE);
}

void PCStats::Device::Mockup::PasswordMockup::draw_letter_row(UI::Core::IPainter& in_painter,
                                                              const char*         in_letters_ptr,
                                                              const int32_t       in_x,
                                                              const int32_t       in_row)
{
    int32_t x = in_x;

    for (const char* letter_ptr = in_letters_ptr; *letter_ptr != '\0'; letter_ptr++)
    {
        const char label_u8vec2[2] = {*letter_ptr, '\0'};

        draw_key(in_painter,
                 label_u8vec2,
                 x,
                 in_row,
                 KEY_WIDTH,
                 UI::Core::Theme::COLOR_SURFACE);

        x += KEY_PITCH_X;
    }
}
