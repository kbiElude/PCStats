#pragma once

#include <cstdint>

#include "types.h"

namespace PCStats::Device::UI::Widgets
{
    // The rules of Shift, caps lock and the symbol pages.
    class KeyboardState
    {
    public:
        KeyboardLayer get_layer         () const;
        void          on_character_typed(const char in_character);
        // A second tap in quick succession locks capitals.
        void on_shift_tapped      (const uint32_t in_now_ms);
        void on_symbol_page_tapped();
        // Switches between letters and symbols.
        void on_symbols_tapped();
        void reset            ();

    private:
        KeyboardLayer m_layer             = KeyboardLayer::LOWERCASE;
        uint32_t      m_shift_tap_time_ms = 0;
    };
}
