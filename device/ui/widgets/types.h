#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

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

    struct BarChartContent
    {
        std::vector<float> average_vec;
        float              max_value   = 100.0f;
        std::vector<float> peak_vec;
    };

    struct ButtonStyle
    {
        uint32_t           fill_color         = 0;
        bool               has_preview        = false;
        UI::Core::FontSize label_size         = UI::Core::FontSize::BODY;
        uint32_t           pressed_fill_color = 0;
        uint32_t           text_color         = 0;
    };

    typedef std::function<void(const uint32_t in_index)> IndexFunc;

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

    struct TabContent
    {
        bool        is_selected = false;
        // Greyed.
        bool        is_stale    = false;
        std::string label;
    };

    typedef std::vector<TabContent> TabContentVec;

    struct TableRow
    {
        std::vector<std::string> cell_vec;
        std::string              name;
    };

    struct TableContent
    {
        std::vector<std::string> column_name_vec;
        std::vector<TableRow>    row_vec;
    };

    struct TimeGraphContent
    {
        // One list of values per line, oldest first; NaN leaves a gap.
        std::vector<std::vector<float>> channel_vec;
        float                           max_value = 1.0f;
        std::string                     scale_label;
        std::string                     span_label;
    };

    typedef std::function<void(const KeyboardKey& in_key)> KeyboardKeyFunc;
}
