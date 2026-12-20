#include "font_set.h"

#include "font_data.h"

const lgfx::IFont* PCStats::Device::UI::Core::FontSet::get_font_ptr(const FontSize in_size) const
{
    const lgfx::IFont* result_ptr = nullptr;

    switch (in_size)
    {
        case FontSize::BODY:
        {
            result_ptr = &m_body_font;

            break;
        }

        case FontSize::SMALL:
        {
            result_ptr = &m_small_font;

            break;
        }

        case FontSize::TITLE:
        {
            result_ptr = &m_title_font;

            break;
        }

        default:
        {
            ::abort();
        }
    }

    return result_ptr;
}

bool PCStats::Device::UI::Core::FontSet::init()
{
    bool is_body_loaded  = false;
    bool is_small_loaded = false;
    bool is_title_loaded = false;
    bool result          = false;

    m_body_data.set (FontData::BODY_FONT_U8VEC);
    m_small_data.set(FontData::SMALL_FONT_U8VEC);
    m_title_data.set(FontData::TITLE_FONT_U8VEC);

    is_body_loaded  = m_body_font.loadFont (&m_body_data);
    is_small_loaded = m_small_font.loadFont(&m_small_data);
    is_title_loaded = m_title_font.loadFont(&m_title_data);

    result = is_body_loaded  &&
             is_small_loaded &&
             is_title_loaded;

    return result;
}
