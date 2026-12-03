#pragma once

#include <M5GFX.h>

#include "types.h"

namespace PCStats::Device::UI::Core
{
    // The three UI fonts, parsed once so that switching between them is cheap.
    class FontSet
    {
    public:
        const lgfx::IFont* get_font_ptr(const FontSize in_size) const;
        bool               init        ();

    private:
        lgfx::PointerWrapper m_body_data;
        lgfx::VLWfont        m_body_font;
        lgfx::PointerWrapper m_small_data;
        lgfx::VLWfont        m_small_font;
        lgfx::PointerWrapper m_title_data;
        lgfx::VLWfont        m_title_font;
    };
}
