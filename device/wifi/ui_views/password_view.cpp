#include "password_view.h"

#include <cstdlib>

#include "../../ui/core/theme.h"
#include "../../ui/core/utils.h"

namespace PCStats::Device::Wifi::UIViews
{
    // The row above the keyboard: Back, the password field and Join.
    static constexpr int32_t BACK_BUTTON_X      = 4;
    static constexpr int32_t JOIN_BUTTON_X      = 260;
    static constexpr int32_t TOP_BUTTON_PADDING = 3;
    static constexpr int32_t TOP_BUTTON_WIDTH   = 56;
    static constexpr int32_t TOP_ROW_HEIGHT     = 40;
    static constexpr int32_t TOP_ROW_Y          = 3;
}

PCStats::Device::Wifi::UIViews::PasswordView::PasswordView(IPasswordViewListener& in_listener)
    :m_back_button      (UI::Core::Utils::make_rect(BACK_BUTTON_X,
                                                    TOP_ROW_Y,
                                                    TOP_BUTTON_WIDTH,
                                                    TOP_ROW_HEIGHT),
                         TOP_BUTTON_PADDING,
                         "Back",
                         {UI::Core::Theme::COLOR_SURFACE_RAISED,
                          /* has_preview */ false,
                          UI::Core::FontSize::SMALL,
                          UI::Core::Theme::COLOR_SURFACE_RAISED_PRESSED,
                          UI::Core::Theme::COLOR_TEXT},
                         [this] { m_listener.on_back_requested(); }),
     m_join_button      (UI::Core::Utils::make_rect(JOIN_BUTTON_X,
                                                    TOP_ROW_Y,
                                                    TOP_BUTTON_WIDTH,
                                                    TOP_ROW_HEIGHT),
                         TOP_BUTTON_PADDING,
                         "Join",
                         {UI::Core::Theme::COLOR_ACCENT,
                          /* has_preview */ false,
                          UI::Core::FontSize::SMALL,
                          UI::Core::Theme::COLOR_ACCENT_PRESSED,
                          UI::Core::Theme::COLOR_ON_ACCENT},
                         [this] { m_listener.on_join_requested(); }),
     m_keyboard         ([this](const UI::Widgets::KeyboardKey& in_key) { on_key(in_key); }),
     m_listener         (in_listener),
     m_visibility_button(UI::Widgets::Keyboard::make_corner_key_rect(),
                         TOP_BUTTON_PADDING,
                         "Show",
                         {UI::Core::Theme::COLOR_SURFACE_RAISED,
                          /* has_preview */ false,
                          UI::Core::FontSize::SMALL,
                          UI::Core::Theme::COLOR_SURFACE_RAISED_PRESSED,
                          UI::Core::Theme::COLOR_TEXT},
                         [this] { m_listener.on_visibility_toggled(); })
{
    add_widget(&m_back_button);
    add_widget(&m_join_button);
    add_widget(&m_visibility_button);
    add_widget(&m_keyboard);
}

void PCStats::Device::Wifi::UIViews::PasswordView::draw_content(UI::Core::IPainter& in_painter) const
{
    const UI::Core::Rect field_rect = make_field_rect();

    in_painter.fill_round_rect(field_rect,
                               UI::Core::Theme::CORNER_RADIUS,
                               UI::Core::Theme::COLOR_SURFACE);

    if (m_shown_password.empty() )
    {
        draw_placeholder(in_painter);
    }
    else
    {
        draw_password(in_painter);
    }
}

void PCStats::Device::Wifi::UIViews::PasswordView::draw_password(UI::Core::IPainter& in_painter) const
{
    constexpr int32_t CURSOR_GAP    = 2;
    constexpr int32_t CURSOR_HEIGHT = 22;
    constexpr int32_t CURSOR_WIDTH  = 2;

    const UI::Core::Rect text_rect = make_field_text_rect();
    const int32_t        center_y  = UI::Core::Utils::get_center(text_rect).y;

    const int32_t text_width = in_painter.get_text_width(m_shown_password.c_str(),
                                                         UI::Core::FontSize::BODY);

    // A long password scrolls: its end stays visible.
    const bool            is_too_long = (text_width > text_rect.width);
    const int32_t         end_x       = is_too_long ? text_rect.x + text_rect.width
                                                    : text_rect.x + text_width;
    const UI::Core::Point text_anchor = UI::Core::Utils::make_point(is_too_long ? end_x
                                                                                : text_rect.x,
                                                                    center_y);
    const UI::Core::Rect  cursor_rect = UI::Core::Utils::make_rect (end_x + CURSOR_GAP,
                                                                    center_y - CURSOR_HEIGHT / 2,
                                                                    CURSOR_WIDTH,
                                                                    CURSOR_HEIGHT);

    in_painter.set_clip  (text_rect);
    in_painter.draw_text (m_shown_password.c_str(),
                          text_anchor,
                          UI::Core::FontSize::BODY,
                          is_too_long ? UI::Core::TextAlign::RIGHT
                                      : UI::Core::TextAlign::LEFT,
                          UI::Core::Theme::COLOR_TEXT);
    in_painter.clear_clip();
    in_painter.fill_rect (cursor_rect,
                          UI::Core::Theme::COLOR_ACCENT);
}

void PCStats::Device::Wifi::UIViews::PasswordView::draw_placeholder(UI::Core::IPainter& in_painter) const
{
    const UI::Core::Rect  text_rect   = make_field_text_rect();
    const UI::Core::Point text_anchor = UI::Core::Utils::make_point(text_rect.x,
                                                                    UI::Core::Utils::get_center(text_rect).y);
    const std::string     full_text   = "Password for " + m_network_name;
    const std::string     shown_text  = UI::Core::Utils::fit_text  (in_painter,
                                                                    full_text,
                                                                    UI::Core::FontSize::SMALL,
                                                                    text_rect.width);

    in_painter.draw_text(shown_text.c_str(),
                         text_anchor,
                         UI::Core::FontSize::SMALL,
                         UI::Core::TextAlign::LEFT,
                         UI::Core::Theme::COLOR_TEXT_DIM);
}

PCStats::Device::UI::Core::Rect PCStats::Device::Wifi::UIViews::PasswordView::make_field_rect()
{
    constexpr int32_t FIELD_WIDTH = 192;
    constexpr int32_t FIELD_X     = 64;

    return UI::Core::Utils::make_rect(FIELD_X,
                                      TOP_ROW_Y,
                                      FIELD_WIDTH,
                                      TOP_ROW_HEIGHT);
}

PCStats::Device::UI::Core::Rect PCStats::Device::Wifi::UIViews::PasswordView::make_field_text_rect()
{
    constexpr int32_t TEXT_MARGIN = 8;

    const UI::Core::Rect field_rect = make_field_rect();

    return UI::Core::Utils::make_rect(field_rect.x + TEXT_MARGIN,
                                      field_rect.y,
                                      field_rect.width - 2 * TEXT_MARGIN,
                                      field_rect.height);
}

void PCStats::Device::Wifi::UIViews::PasswordView::on_key(const UI::Widgets::KeyboardKey& in_key)
{
    switch (in_key.type)
    {
        case UI::Widgets::KeyboardKeyType::CHARACTER:
        {
            m_listener.on_character_typed(in_key.character);

            break;
        }

        case UI::Widgets::KeyboardKeyType::DELETE:
        {
            m_listener.on_delete_requested();

            break;
        }

        case UI::Widgets::KeyboardKeyType::SHIFT:
        {
            m_listener.on_shift_tapped();

            break;
        }

        case UI::Widgets::KeyboardKeyType::SYMBOL_PAGE:
        {
            m_listener.on_symbol_page_tapped();

            break;
        }

        case UI::Widgets::KeyboardKeyType::SYMBOLS:
        {
            m_listener.on_symbols_tapped();

            break;
        }

        default:
        {
            ::abort();
        }
    }
}

void PCStats::Device::Wifi::UIViews::PasswordView::show_join_enabled(const bool in_is_enabled)
{
    if (in_is_enabled != m_join_button.is_enabled() )
    {
        m_join_button.set_enabled(in_is_enabled);

        invalidate(m_join_button.get_bounds() );
    }
}

void PCStats::Device::Wifi::UIViews::PasswordView::show_keyboard(const UI::Widgets::KeyboardLayer in_layer)
{
    const bool has_changed = m_keyboard.set_layer(in_layer);

    if (has_changed)
    {
        invalidate(m_keyboard.get_bounds() );
    }
}

void PCStats::Device::Wifi::UIViews::PasswordView::show_network_name(const std::string& in_name)
{
    const UI::Core::Rect field_rect = make_field_rect();

    m_network_name = in_name;

    invalidate(field_rect);
}

void PCStats::Device::Wifi::UIViews::PasswordView::show_password(const std::string& in_shown_text)
{
    if (in_shown_text != m_shown_password)
    {
        const UI::Core::Rect field_rect = make_field_rect();

        m_shown_password = in_shown_text;

        invalidate(field_rect);
    }
}

void PCStats::Device::Wifi::UIViews::PasswordView::show_visibility(const bool in_is_password_visible)
{
    m_visibility_button.set_label(in_is_password_visible ? "Hide"
                                                         : "Show");

    invalidate(m_visibility_button.get_bounds() );
}

void PCStats::Device::Wifi::UIViews::PasswordView::tick(const uint32_t in_now_ms)
{
    m_keyboard.tick(in_now_ms);
}
