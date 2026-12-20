#include "keyboard_state.h"

#include <cctype>
#include <cstdlib>

PCStats::Device::UI::Widgets::KeyboardLayer PCStats::Device::UI::Widgets::KeyboardState::get_layer() const
{
    return m_layer;
}

void PCStats::Device::UI::Widgets::KeyboardState::on_character_typed(const char in_character)
{
    const bool is_letter = (std::isalpha(static_cast<unsigned char>(in_character) ) != 0);

    // An unlocked Shift lasts for one letter.
    if (m_layer   == KeyboardLayer::UPPERCASE &&
        is_letter == true)
    {
        m_layer = KeyboardLayer::LOWERCASE;
    }
}

void PCStats::Device::UI::Widgets::KeyboardState::on_shift_tapped(const uint32_t in_now_ms)
{
    constexpr uint32_t DOUBLE_TAP_MS = 400;

    switch (m_layer)
    {
        case KeyboardLayer::LOWERCASE:
        {
            m_layer             = KeyboardLayer::UPPERCASE;
            m_shift_tap_time_ms = in_now_ms;

            break;
        }

        case KeyboardLayer::UPPERCASE:
        {
            const bool is_double_tap = (in_now_ms - m_shift_tap_time_ms <= DOUBLE_TAP_MS);

            m_layer = is_double_tap ? KeyboardLayer::UPPERCASE_LOCKED
                                    : KeyboardLayer::LOWERCASE;

            break;
        }

        case KeyboardLayer::UPPERCASE_LOCKED:
        {
            m_layer = KeyboardLayer::LOWERCASE;

            break;
        }

        case KeyboardLayer::SYMBOLS:
        case KeyboardLayer::SYMBOLS_EXTRA:
        default:
        {
            // The symbol layers have no Shift key.
            ::abort();
        }
    }
}

void PCStats::Device::UI::Widgets::KeyboardState::on_symbol_page_tapped()
{
    switch (m_layer)
    {
        case KeyboardLayer::SYMBOLS:
        {
            m_layer = KeyboardLayer::SYMBOLS_EXTRA;

            break;
        }

        case KeyboardLayer::SYMBOLS_EXTRA:
        {
            m_layer = KeyboardLayer::SYMBOLS;

            break;
        }

        case KeyboardLayer::LOWERCASE:
        case KeyboardLayer::UPPERCASE:
        case KeyboardLayer::UPPERCASE_LOCKED:
        default:
        {
            // The letter layers have no page key.
            ::abort();
        }
    }
}

void PCStats::Device::UI::Widgets::KeyboardState::on_symbols_tapped()
{
    const bool is_showing_symbols = m_layer == KeyboardLayer::SYMBOLS       ||
                                    m_layer == KeyboardLayer::SYMBOLS_EXTRA;

    m_layer = is_showing_symbols ? KeyboardLayer::LOWERCASE
                                 : KeyboardLayer::SYMBOLS;
}

void PCStats::Device::UI::Widgets::KeyboardState::reset()
{
    m_layer             = KeyboardLayer::LOWERCASE;
    m_shift_tap_time_ms = 0;
}
