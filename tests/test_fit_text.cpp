#include <gtest/gtest.h>

#include <cstring>

#include "ui/core/utils.h"

namespace Core = PCStats::Device::UI::Core;

namespace
{
    // Every byte is ten pixels wide.
    class ByteWidthPainter : public Core::IPainter
    {
    public:
        void    clear_clip     ()                                                                                          override {}
        void    draw_text      (const char*, const Core::Point&, const Core::FontSize, const Core::TextAlign, const uint32_t) override {}
        void    fill_circle    (const Core::Point&, const int32_t, const uint32_t)                                         override {}
        void    fill_rect      (const Core::Rect&, const uint32_t)                                                         override {}
        void    fill_round_rect(const Core::Rect&, const int32_t, const uint32_t)                                          override {}
        void    set_clip       (const Core::Rect&)                                                                         override {}
        int32_t get_text_width (const char* in_text_ptr, const Core::FontSize)                                             override
        {
            return static_cast<int32_t>(std::strlen(in_text_ptr) ) * 10;
        }
    };
}

TEST(FitText, KeepsTextThatFits)
{
    ByteWidthPainter painter;

    EXPECT_EQ(Core::Utils::fit_text(painter, "Home", Core::FontSize::BODY, 40), "Home");
}

TEST(FitText, CutsWholeCharactersAndAddsAnEllipsis)
{
    ByteWidthPainter painter;

    // "ó" is two bytes; cutting between them would leave broken UTF-8.
    EXPECT_EQ(Core::Utils::fit_text(painter, "ab\xC3\xB3" "defgh", Core::FontSize::BODY, 60), "ab\xE2\x80\xA6");
}
