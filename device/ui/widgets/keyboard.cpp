#include "keyboard.h"

#include <cctype>
#include <cstdlib>

#include "../core/theme.h"
#include "../core/utils.h"

namespace PCStats::Device::UI::Widgets
{
    static constexpr int32_t BOTTOM_ROW        = 3;
    static constexpr int32_t CORNER_KEY_WIDTH  = 61;
    static constexpr int32_t CORNER_KEY_X      = 258;
    static constexpr int32_t KEY_HEIGHT        = 46;
    static constexpr int32_t KEY_PITCH_X       = 32;
    static constexpr int32_t KEY_PITCH_Y       = 48;
    static constexpr int32_t KEY_TOUCH_PADDING = 2;
    static constexpr int32_t KEY_WIDTH         = 30;
    static constexpr int32_t KEYBOARD_TOP_Y    = 48;
}

PCStats::Device::UI::Widgets::Keyboard::Keyboard(const KeyboardKeyFunc& in_on_key_func)
    :WidgetBase   (make_bounds(),
                   /* in_touch_padding */ 0),
     m_on_key_func(in_on_key_func),
     m_redraw_rect(make_bounds() )
{
    add_layer(KeyboardLayer::LOWERCASE);
    add_layer(KeyboardLayer::SYMBOLS);
    add_layer(KeyboardLayer::SYMBOLS_EXTRA);
    add_layer(KeyboardLayer::UPPERCASE);
    add_layer(KeyboardLayer::UPPERCASE_LOCKED);
}

void PCStats::Device::UI::Widgets::Keyboard::add_character_keys(const KeyboardLayer in_layer,
                                                                const char*         in_characters_ptr,
                                                                const int32_t       in_x,
                                                                const int32_t       in_row)
{
    const ButtonStyle style =
    {
        UI::Core::Theme::COLOR_SURFACE,
        /* has_preview */ true,
        UI::Core::FontSize::BODY,
        UI::Core::Theme::COLOR_SURFACE_PRESSED,
        UI::Core::Theme::COLOR_TEXT
    };

    int32_t x = in_x;

    for (const char* character_ptr = in_characters_ptr; *character_ptr != '\0'; character_ptr++)
    {
        const char           label_u8vec2[2] = {*character_ptr, '\0'};
        const UI::Core::Rect key_rect        = make_key_rect(x,
                                                             in_row,
                                                             KEY_WIDTH);
        KeyboardKey          key;

        key.character = *character_ptr;
        key.type      = KeyboardKeyType::CHARACTER;

        add_key(in_layer,
                key,
                label_u8vec2,
                key_rect,
                style);

        x += KEY_PITCH_X;
    }
}

PCStats::Device::UI::Widgets::Button* PCStats::Device::UI::Widgets::Keyboard::add_key(const KeyboardLayer   in_layer,
                                                                                      const KeyboardKey&    in_key,
                                                                                      const char*           in_label_ptr,
                                                                                      const UI::Core::Rect& in_rect,
                                                                                      const ButtonStyle&    in_style)
{
    const KeyboardKey key                = in_key;
    const ActionFunc  on_activated_func  = [this, key]
    {
        m_on_key_func(key);
    };
    ButtonPtrVec&     key_ptr_vec        = m_key_ptr_vec_array[static_cast<uint32_t>(in_layer)];

    key_ptr_vec.emplace_back(new Button(in_rect,
                                        KEY_TOUCH_PADDING,
                                        in_label_ptr,
                                        in_style,
                                        on_activated_func) );

    return key_ptr_vec.back().get();
}

void PCStats::Device::UI::Widgets::Keyboard::add_layer(const KeyboardLayer in_layer)
{
    constexpr int32_t DELETE_KEY_X      = 274;
    constexpr int32_t LEFT_KEY_X        = 1;
    constexpr int32_t N_CHARACTER_ROWS  = 3;
    constexpr int32_t SIDE_KEY_WIDTH    = 45;
    constexpr int32_t SPACE_KEY_WIDTH   = 190;
    constexpr int32_t SPACE_KEY_X       = 65;
    // The Shift and Delete keys flank the last character row.
    constexpr int32_t SIDE_KEY_ROW      = N_CHARACTER_ROWS - 1;

    const ButtonStyle function_style =
    {
        UI::Core::Theme::COLOR_SURFACE_RAISED,
        /* has_preview */ false,
        UI::Core::FontSize::SMALL,
        UI::Core::Theme::COLOR_SURFACE_RAISED_PRESSED,
        UI::Core::Theme::COLOR_TEXT
    };
    const ButtonStyle locked_style =
    {
        UI::Core::Theme::COLOR_ACCENT,
        /* has_preview */ false,
        UI::Core::FontSize::SMALL,
        UI::Core::Theme::COLOR_ACCENT_PRESSED,
        UI::Core::Theme::COLOR_ON_ACCENT
    };
    const ButtonStyle shifted_style =
    {
        UI::Core::Theme::COLOR_TEXT,
        /* has_preview */ false,
        UI::Core::FontSize::SMALL,
        UI::Core::Theme::COLOR_TEXT_DIM,
        UI::Core::Theme::COLOR_BACKGROUND
    };
    const ButtonStyle space_style =
    {
        UI::Core::Theme::COLOR_SURFACE,
        /* has_preview */ false,
        UI::Core::FontSize::SMALL,
        UI::Core::Theme::COLOR_SURFACE_PRESSED,
        UI::Core::Theme::COLOR_TEXT
    };

    const char*     page_label_ptr                  = nullptr;
    ButtonStyle     page_style                      = function_style;
    KeyboardKeyType page_type                       = KeyboardKeyType::SHIFT;
    const char*     row_ptr_array[N_CHARACTER_ROWS] = {};
    const char*     symbols_label_ptr               = "?123";

    switch (in_layer)
    {
        case KeyboardLayer::LOWERCASE:
        {
            page_label_ptr   = "Shift";
            row_ptr_array[0] = "qwertyuiop";
            row_ptr_array[1] = "asdfghjkl";
            row_ptr_array[2] = "zxcvbnm";

            break;
        }

        case KeyboardLayer::SYMBOLS:
        {
            page_label_ptr    = "#+=";
            page_type         = KeyboardKeyType::SYMBOL_PAGE;
            row_ptr_array[0]  = "1234567890";
            row_ptr_array[1]  = "-/:;()$&@";
            row_ptr_array[2]  = ".,?!'\"+";
            symbols_label_ptr = "ABC";

            break;
        }

        case KeyboardLayer::SYMBOLS_EXTRA:
        {
            page_label_ptr    = "123";
            page_type         = KeyboardKeyType::SYMBOL_PAGE;
            row_ptr_array[0]  = "[]{}#%^*=_";
            row_ptr_array[1]  = "\\|~<>`";
            row_ptr_array[2]  = "";
            symbols_label_ptr = "ABC";

            break;
        }

        case KeyboardLayer::UPPERCASE:
        case KeyboardLayer::UPPERCASE_LOCKED:
        {
            const bool is_locked = (in_layer == KeyboardLayer::UPPERCASE_LOCKED);

            page_label_ptr   = is_locked ? "CAPS"
                                         : "Shift";
            page_style       = is_locked ? locked_style
                                         : shifted_style;
            row_ptr_array[0] = "QWERTYUIOP";
            row_ptr_array[1] = "ASDFGHJKL";
            row_ptr_array[2] = "ZXCVBNM";

            break;
        }

        default:
        {
            ::abort();
        }
    }

    // Each row is centred.
    for (int32_t n_row = 0; n_row < N_CHARACTER_ROWS; n_row++)
    {
        const int32_t n_characters = static_cast<int32_t>(std::char_traits<char>::length(row_ptr_array[n_row]) );
        const int32_t row_x        = (UI::Core::Theme::SCREEN_WIDTH - n_characters * KEY_PITCH_X) / 2 + 1;

        add_character_keys(in_layer,
                           row_ptr_array[n_row],
                           row_x,
                           n_row);
    }

    {
        const UI::Core::Rect delete_rect  = make_key_rect(DELETE_KEY_X,
                                                          SIDE_KEY_ROW,
                                                          SIDE_KEY_WIDTH);
        const UI::Core::Rect page_rect    = make_key_rect(LEFT_KEY_X,
                                                          SIDE_KEY_ROW,
                                                          SIDE_KEY_WIDTH);
        const UI::Core::Rect space_rect   = make_key_rect(SPACE_KEY_X,
                                                          BOTTOM_ROW,
                                                          SPACE_KEY_WIDTH);
        const UI::Core::Rect symbols_rect = make_key_rect(LEFT_KEY_X,
                                                          BOTTOM_ROW,
                                                          CORNER_KEY_WIDTH);

        KeyboardKey delete_key;
        KeyboardKey page_key;
        KeyboardKey space_key;
        KeyboardKey symbols_key;

        delete_key.type     = KeyboardKeyType::DELETE;
        page_key.type       = page_type;
        space_key.character = ' ';
        space_key.type      = KeyboardKeyType::CHARACTER;
        symbols_key.type    = KeyboardKeyType::SYMBOLS;

        add_key(in_layer,
                page_key,
                page_label_ptr,
                page_rect,
                page_style);
        add_key(in_layer,
                symbols_key,
                symbols_label_ptr,
                symbols_rect,
                function_style);
        add_key(in_layer,
                space_key,
                "space",
                space_rect,
                space_style);

        m_delete_key_ptr_array[static_cast<uint32_t>(in_layer)] = add_key(in_layer,
                                                                          delete_key,
                                                                          "Del",
                                                                          delete_rect,
                                                                          function_style);
    }
}

void PCStats::Device::UI::Widgets::Keyboard::draw(UI::Core::IPainter& in_painter) const
{
    for (const std::unique_ptr<Button>& key_ptr : m_key_ptr_vec_array[static_cast<uint32_t>(m_layer)])
    {
        key_ptr->draw(in_painter);
    }
}

void PCStats::Device::UI::Widgets::Keyboard::draw_overlay(UI::Core::IPainter& in_painter) const
{
    if (m_pressed_key_ptr != nullptr)
    {
        m_pressed_key_ptr->draw_overlay(in_painter);
    }
}

PCStats::Device::UI::Widgets::Button* PCStats::Device::UI::Widgets::Keyboard::find_key_ptr(const UI::Core::Point& in_point) const
{
    Button* result_ptr = nullptr;

    for (const std::unique_ptr<Button>& key_ptr : m_key_ptr_vec_array[static_cast<uint32_t>(m_layer)])
    {
        const bool is_hit = key_ptr->contains(in_point);

        if (is_hit)
        {
            result_ptr = key_ptr.get();

            break;
        }
    }

    return result_ptr;
}

PCStats::Device::UI::Core::Rect PCStats::Device::UI::Widgets::Keyboard::get_redraw_rect() const
{
    return m_redraw_rect;
}

PCStats::Device::UI::Core::Rect PCStats::Device::UI::Widgets::Keyboard::make_bounds()
{
    const int32_t top_y = KEYBOARD_TOP_Y - KEY_TOUCH_PADDING;

    return UI::Core::Utils::make_rect(0,
                                      top_y,
                                      UI::Core::Theme::SCREEN_WIDTH,
                                      UI::Core::Theme::SCREEN_HEIGHT - top_y);
}

PCStats::Device::UI::Core::Rect PCStats::Device::UI::Widgets::Keyboard::make_corner_key_rect()
{
    return make_key_rect(CORNER_KEY_X,
                         BOTTOM_ROW,
                         CORNER_KEY_WIDTH);
}

PCStats::Device::UI::Core::Rect PCStats::Device::UI::Widgets::Keyboard::make_key_rect(const int32_t in_x,
                                                                                      const int32_t in_row,
                                                                                      const int32_t in_width)
{
    return UI::Core::Utils::make_rect(in_x,
                                      KEYBOARD_TOP_Y + KEY_PITCH_Y * in_row,
                                      in_width,
                                      KEY_HEIGHT);
}

bool PCStats::Device::UI::Widgets::Keyboard::move_to_key(const UI::Core::TouchEvent& in_event)
{
    Button*    key_ptr = find_key_ptr(in_event.position);
    const bool result  = (key_ptr != m_pressed_key_ptr);

    if (result)
    {
        UI::Core::Rect changed_rect = (key_ptr != nullptr) ? key_ptr->get_redraw_rect()
                                                           : m_pressed_key_ptr->get_redraw_rect();

        if (m_pressed_key_ptr != nullptr)
        {
            const UI::Core::Rect left_rect = m_pressed_key_ptr->get_redraw_rect();

            changed_rect = UI::Core::Utils::get_bounding_rect(changed_rect,
                                                              left_rect);

            m_pressed_key_ptr->release();
        }

        if (key_ptr != nullptr)
        {
            key_ptr->on_touch(in_event);
        }

        m_has_repeated    = false;
        m_is_repeat_timed = false;
        m_pressed_key_ptr = key_ptr;
        m_redraw_rect     = changed_rect;
    }

    return result;
}

void PCStats::Device::UI::Widgets::Keyboard::on_activated()
{
    // Only the keys are activated.
}

bool PCStats::Device::UI::Widgets::Keyboard::on_touch(const UI::Core::TouchEvent& in_event)
{
    bool result = false;

    switch (in_event.phase)
    {
        case UI::Core::TouchPhase::MOVE:
        {
            result = move_to_key(in_event);

            break;
        }

        case UI::Core::TouchPhase::PRESS:
        {
            release();

            result = move_to_key(in_event);

            break;
        }

        case UI::Core::TouchPhase::RELEASE:
        {
            result = release_key(in_event);

            break;
        }

        default:
        {
            ::abort();
        }
    }

    return result;
}

void PCStats::Device::UI::Widgets::Keyboard::release()
{
    if (m_pressed_key_ptr != nullptr)
    {
        m_pressed_key_ptr->release();

        m_pressed_key_ptr = nullptr;
    }

    m_has_repeated    = false;
    m_is_repeat_timed = false;
}

bool PCStats::Device::UI::Widgets::Keyboard::release_key(const UI::Core::TouchEvent& in_event)
{
    Button*    key_ptr      = m_pressed_key_ptr;
    const bool has_repeated = m_has_repeated;
    const bool result       = (key_ptr != nullptr);

    if (result)
    {
        m_redraw_rect = key_ptr->get_redraw_rect();

        // Forgotten first: activating the key may switch the layer.
        m_has_repeated    = false;
        m_is_repeat_timed = false;
        m_pressed_key_ptr = nullptr;

        if (has_repeated)
        {
            // The repeats have done the deleting.
            key_ptr->release();
        }
        else
        {
            key_ptr->on_touch(in_event);
        }
    }

    return result;
}

bool PCStats::Device::UI::Widgets::Keyboard::set_layer(const KeyboardLayer in_layer)
{
    const bool result = (in_layer != m_layer);

    if (result)
    {
        release();

        m_layer = in_layer;
    }

    return result;
}

void PCStats::Device::UI::Widgets::Keyboard::tick(const uint32_t in_now_ms)
{
    constexpr uint32_t REPEAT_DELAY_MS  = 500;
    constexpr uint32_t REPEAT_PERIOD_MS = 100;

    const bool is_delete_held = m_pressed_key_ptr != nullptr                                                &&
                                m_pressed_key_ptr == m_delete_key_ptr_array[static_cast<uint32_t>(m_layer)];

    if (is_delete_held)
    {
        if (m_is_repeat_timed == false)
        {
            m_is_repeat_timed = true;
            m_next_repeat_ms  = in_now_ms + REPEAT_DELAY_MS;
        }
        else
        if (static_cast<int32_t>(in_now_ms - m_next_repeat_ms) >= 0)
        {
            KeyboardKey delete_key;

            delete_key.type  = KeyboardKeyType::DELETE;
            m_has_repeated   = true;
            m_next_repeat_ms = in_now_ms + REPEAT_PERIOD_MS;

            m_on_key_func(delete_key);
        }
    }
}
