#include "connection_result_mockup.h"

#include "../ui/core/theme.h"
#include "../ui/core/utils.h"

PCStats::Device::Mockup::ConnectionResultMockup::ConnectionResultMockup(const bool                     in_is_success,
                                                                        const UI::Widgets::ActionFunc& in_on_change_network_func,
                                                                        const UI::Widgets::ActionFunc& in_on_retry_func)
    :m_is_success(in_is_success)
{
    constexpr int32_t BUTTON_TOP_Y = 180;
    constexpr int32_t GAP          = 8;
    constexpr int32_t RETRY_WIDTH  = 104;

    const int32_t full_width = UI::Core::Theme::SCREEN_WIDTH - 2 * UI::Core::Theme::MARGIN;

    const int32_t change_width = in_is_success ? full_width
                                               : full_width - GAP - RETRY_WIDTH;

    const UI::Core::Rect change_rect = UI::Core::Utils::make_rect(UI::Core::Theme::MARGIN,
                                                                  BUTTON_TOP_Y,
                                                                  change_width,
                                                                  UI::Core::Theme::BUTTON_HEIGHT);

    const UI::Widgets::ButtonStyle change_style =
    {
        UI::Core::Theme::COLOR_SURFACE_RAISED,
        /* has_preview */ false,
        UI::Core::FontSize::BODY,
        UI::Core::Theme::COLOR_SURFACE_RAISED_PRESSED,
        UI::Core::Theme::COLOR_TEXT
    };

    m_change_button_ptr.reset(new UI::Widgets::Button(change_rect,
                                                      /* in_touch_padding */ 0,
                                                      "Change network",
                                                      change_style,
                                                      in_on_change_network_func) );

    add_widget(m_change_button_ptr.get() );

    if (in_is_success == false)
    {
        const UI::Core::Rect retry_rect = UI::Core::Utils::make_rect(UI::Core::Theme::MARGIN + change_width + GAP,
                                                                     BUTTON_TOP_Y,
                                                                     RETRY_WIDTH,
                                                                     UI::Core::Theme::BUTTON_HEIGHT);

        const UI::Widgets::ButtonStyle retry_style =
        {
            UI::Core::Theme::COLOR_ACCENT,
            /* has_preview */ false,
            UI::Core::FontSize::BODY,
            UI::Core::Theme::COLOR_ACCENT_PRESSED,
            UI::Core::Theme::COLOR_ON_ACCENT
        };

        m_retry_button_ptr.reset(new UI::Widgets::Button(retry_rect,
                                                         /* in_touch_padding */ 0,
                                                         "Retry",
                                                         retry_style,
                                                         in_on_retry_func) );

        add_widget(m_retry_button_ptr.get() );
    }
}

void PCStats::Device::Mockup::ConnectionResultMockup::draw_content(UI::Core::IPainter& in_painter) const
{
    constexpr int32_t DOT_RADIUS = 7;
    constexpr int32_t TITLE_Y    = 34;

    const UI::Core::Point dot_center   = UI::Core::Utils::make_point(UI::Core::Theme::MARGIN + DOT_RADIUS,
                                                                     TITLE_Y);
    const uint32_t        dot_color    = m_is_success ? UI::Core::Theme::COLOR_SUCCESS
                                                      : UI::Core::Theme::COLOR_FAILURE;
    const UI::Core::Point name_anchor  = UI::Core::Utils::make_point(UI::Core::Theme::MARGIN,
                                                                     70);
    const UI::Core::Point title_anchor = UI::Core::Utils::make_point(UI::Core::Theme::MARGIN + 3 * DOT_RADIUS + 4,
                                                                     TITLE_Y);
    const char* const     title_ptr    = m_is_success ? "Connected"
                                                      : "Not connected";

    in_painter.fill_circle(dot_center,
                           DOT_RADIUS,
                           dot_color);
    in_painter.draw_text  (title_ptr,
                           title_anchor,
                           UI::Core::FontSize::TITLE,
                           UI::Core::TextAlign::LEFT,
                           UI::Core::Theme::COLOR_TEXT);
    in_painter.draw_text  ("HomeNet",
                           name_anchor,
                           UI::Core::FontSize::BODY,
                           UI::Core::TextAlign::LEFT,
                           UI::Core::Theme::COLOR_TEXT_DIM);

    draw_details(in_painter);
}

void PCStats::Device::Mockup::ConnectionResultMockup::draw_detail(UI::Core::IPainter& in_painter,
                                                                  const char*         in_label_ptr,
                                                                  const char*         in_value_ptr,
                                                                  const int32_t       in_center_y)
{
    const UI::Core::Point label_anchor = UI::Core::Utils::make_point(UI::Core::Theme::MARGIN,
                                                                     in_center_y);
    const UI::Core::Point value_anchor = UI::Core::Utils::make_point(UI::Core::Theme::SCREEN_WIDTH - UI::Core::Theme::MARGIN,
                                                                     in_center_y);

    in_painter.draw_text(in_label_ptr,
                         label_anchor,
                         UI::Core::FontSize::SMALL,
                         UI::Core::TextAlign::LEFT,
                         UI::Core::Theme::COLOR_TEXT_DIM);
    in_painter.draw_text(in_value_ptr,
                         value_anchor,
                         UI::Core::FontSize::BODY,
                         UI::Core::TextAlign::RIGHT,
                         UI::Core::Theme::COLOR_TEXT);
}

void PCStats::Device::Mockup::ConnectionResultMockup::draw_details(UI::Core::IPainter& in_painter) const
{
    constexpr int32_t FIRST_ROW_Y  = 112;
    constexpr int32_t SECOND_ROW_Y = 144;

    if (m_is_success)
    {
        draw_detail(in_painter,
                    "IP address",
                    "192.168.1.42",
                    FIRST_ROW_Y);
        draw_detail(in_painter,
                    "Signal",
                    "-54 dBm",
                    SECOND_ROW_Y);
    }
    else
    {
        const UI::Core::Point reason_anchor = UI::Core::Utils::make_point(UI::Core::Theme::MARGIN,
                                                                          FIRST_ROW_Y);

        in_painter.draw_text("The password is probably wrong.",
                             reason_anchor,
                             UI::Core::FontSize::BODY,
                             UI::Core::TextAlign::LEFT,
                             UI::Core::Theme::COLOR_TEXT);
    }
}
