#pragma once

#include <cstdint>
#include <functional>
#include <string>

#include "../core/types.h"

namespace PCStats::Device::UI::Widgets
{
    typedef std::function<void()> ActionFunc;

    // Used as an index.
    enum class KeyboardLayer
    {
        LOWERCASE,
        SYMBOLS,
        SYMBOLS_EXTRA,
        UPPERCASE,
        UPPERCASE_LOCKED
    };

    enum class KeyboardKeyType
    {
        CHARACTER,
        DELETE,
        SHIFT,
        SYMBOL_PAGE,
        SYMBOLS
    };

    struct ButtonStyle
    {
        uint32_t           fill_color         = 0;
        bool               has_preview        = false;
        UI::Core::FontSize label_size         = UI::Core::FontSize::BODY;
        uint32_t           pressed_fill_color = 0;
        uint32_t           text_color         = 0;
    };

    struct KeyboardKey
    {
        // Only for character keys.
        char            character = '\0';
        KeyboardKeyType type      = KeyboardKeyType::CHARACTER;
    };

    struct NetworkRowContent
    {
        bool        is_secured    = false;
        uint32_t    n_signal_bars = 0;
        std::string name;
    };

    typedef std::function<void(const KeyboardKey& in_key)> KeyboardKeyFunc;
}
