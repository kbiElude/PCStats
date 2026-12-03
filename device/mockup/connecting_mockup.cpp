#include "connecting_mockup.h"

#include "../ui/core/theme.h"
#include "../ui/core/utils.h"

namespace PCStats::Device::Mockup
{
    static constexpr int32_t CENTER_X = 160;
}

PCStats::Device::Mockup::ConnectingMockup::ConnectingMockup(const UI::Widgets::ActionFunc& in_on_cancel_func)
{
    constexpr int32_t CANCEL_TOP_Y = 180;
    constexpr int32_t CANCEL_WIDTH = 128;

    const UI::Core::Rect cancel_rect = UI::Core::Utils::make_rect(CENTER_X - CANCEL_WIDTH / 2,
                                                                  CANCEL_TOP_Y,
                                                                  CANCEL_WIDTH,
                                                                  UI::Core::Theme::BUTTON_HEIGHT);

    const UI::Widgets::ButtonStyle cancel_style =
    {
        UI::Core::Theme::COLOR_SURFACE_RAISED,
        /* has_preview */ false,
        UI::Core::FontSize::BODY,
        UI::Core::Theme::COLOR_SURFACE_RAISED_PRESSED,
        UI::Core::Theme::COLOR_TEXT
    };

    m_cancel_button_ptr.reset(new UI::Widgets::Button(cancel_rect,
                                                      /* in_touch_padding */ 0,
                                                      "Cancel",
                                                      cancel_style,
                                                      in_on_cancel_func) );

    add_widget(m_cancel_button_ptr.get() );
}

void PCStats::Device::Mockup::ConnectingMockup::draw_content(UI::Core::IPainter& in_painter) const
{
    constexpr int32_t BAR_HEIGHT = 6;
    constexpr int32_t BAR_LEFT_X = 40;
    constexpr int32_t BAR_TOP_Y  = 132;
    constexpr int32_t BAR_WIDTH  = 240;
    constexpr int32_t ELAPSED_S  = 6;
    constexpr int32_t TIMEOUT_S  = 15;

    const UI::Core::Rect  filled_rect    = UI::Core::Utils::make_rect (BAR_LEFT_X,
                                                                       BAR_TOP_Y,
                                                                       BAR_WIDTH * ELAPSED_S / TIMEOUT_S,
                                                                       BAR_HEIGHT);
    const UI::Core::Point name_anchor    = UI::Core::Utils::make_point(CENTER_X,
                                                                       98);
    const UI::Core::Point seconds_anchor = UI::Core::Utils::make_point(CENTER_X,
                                                                       158);
    const UI::Core::Point title_anchor   = UI::Core::Utils::make_point(CENTER_X,
                                                                       56);
    const UI::Core::Rect  track_rect     = UI::Core::Utils::make_rect (BAR_LEFT_X,
                                                                       BAR_TOP_Y,
                                                                       BAR_WIDTH,
                                                                       BAR_HEIGHT);

    in_painter.draw_text      ("Connecting",
                               title_anchor,
                               UI::Core::FontSize::TITLE,
                               UI::Core::TextAlign::CENTER,
                               UI::Core::Theme::COLOR_TEXT);
    in_painter.draw_text      ("HomeNet",
                               name_anchor,
                               UI::Core::FontSize::BODY,
                               UI::Core::TextAlign::CENTER,
                               UI::Core::Theme::COLOR_TEXT_DIM);
    in_painter.fill_round_rect(track_rect,
                               BAR_HEIGHT / 2,
                               UI::Core::Theme::COLOR_SURFACE_RAISED);
    in_painter.fill_round_rect(filled_rect,
                               BAR_HEIGHT / 2,
                               UI::Core::Theme::COLOR_ACCENT);
    in_painter.draw_text      ("6 s of 15 s",
                               seconds_anchor,
                               UI::Core::FontSize::SMALL,
                               UI::Core::TextAlign::CENTER,
                               UI::Core::Theme::COLOR_TEXT_DIM);
}
