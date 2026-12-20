#include "connection_result_view.h"

#include <cstdlib>

#include "../../ui/core/theme.h"
#include "../../ui/core/utils.h"

namespace PCStats::Device::Wifi::UIViews
{
    static constexpr int32_t BUTTON_GAP   = 8;
    static constexpr int32_t BUTTON_TOP_Y = 180;
    static constexpr int32_t FIRST_ROW_Y  = 112;
    static constexpr int32_t FULL_WIDTH   = 288;
    static constexpr int32_t HALF_WIDTH   = (FULL_WIDTH - BUTTON_GAP) / 2;
    static constexpr int32_t LEFT_X       = 16;
    static constexpr int32_t RIGHT_X      = LEFT_X + HALF_WIDTH + BUTTON_GAP;
}

PCStats::Device::Wifi::UIViews::ConnectionResultView::ConnectionResultView(IConnectionResultViewListener& in_listener)
    :m_change_button(UI::Core::Utils::make_rect(LEFT_X,
                                                BUTTON_TOP_Y,
                                                HALF_WIDTH,
                                                UI::Core::Theme::BUTTON_HEIGHT),
                     /* in_touch_padding */ 0,
                     "Change network",
                     {UI::Core::Theme::COLOR_SURFACE_RAISED,
                      /* has_preview */ false,
                      UI::Core::FontSize::SMALL,
                      UI::Core::Theme::COLOR_SURFACE_RAISED_PRESSED,
                      UI::Core::Theme::COLOR_TEXT},
                     [this] { m_listener.on_change_network_requested(); }),
     m_done_button  (UI::Core::Utils::make_rect(RIGHT_X,
                                                BUTTON_TOP_Y,
                                                HALF_WIDTH,
                                                UI::Core::Theme::BUTTON_HEIGHT),
                     /* in_touch_padding */ 0,
                     "Done",
                     {UI::Core::Theme::COLOR_ACCENT,
                      /* has_preview */ false,
                      UI::Core::FontSize::SMALL,
                      UI::Core::Theme::COLOR_ACCENT_PRESSED,
                      UI::Core::Theme::COLOR_ON_ACCENT},
                     [this] { m_listener.on_done_requested(); }),
     m_listener     (in_listener),
     m_remedy_button(UI::Core::Utils::make_rect(RIGHT_X,
                                                BUTTON_TOP_Y,
                                                HALF_WIDTH,
                                                UI::Core::Theme::BUTTON_HEIGHT),
                     /* in_touch_padding */ 0,
                     "Retry",
                     {UI::Core::Theme::COLOR_ACCENT,
                      /* has_preview */ false,
                      UI::Core::FontSize::SMALL,
                      UI::Core::Theme::COLOR_ACCENT_PRESSED,
                      UI::Core::Theme::COLOR_ON_ACCENT},
                     [this] { m_listener.on_remedy_requested(); })
{
    m_done_button.set_visible(/* in_is_visible */ false);

    add_widget(&m_change_button);
    add_widget(&m_done_button);
    add_widget(&m_remedy_button);
}

void PCStats::Device::Wifi::UIViews::ConnectionResultView::draw_content(UI::Core::IPainter& in_painter) const
{
    constexpr int32_t DOT_RADIUS     = 7;
    constexpr int32_t NAME_CENTER_Y  = 70;
    constexpr int32_t TITLE_CENTER_Y = 34;
    constexpr int32_t TITLE_X        = LEFT_X + 3 * DOT_RADIUS + 4;

    const int32_t max_name_width = UI::Core::Theme::SCREEN_WIDTH - 2 * UI::Core::Theme::MARGIN;

    const UI::Core::Point dot_center   = UI::Core::Utils::make_point(LEFT_X + DOT_RADIUS,
                                                                     TITLE_CENTER_Y);
    const uint32_t        dot_color    = m_is_success ? UI::Core::Theme::COLOR_SUCCESS
                                                      : UI::Core::Theme::COLOR_FAILURE;
    const UI::Core::Point name_anchor  = UI::Core::Utils::make_point(LEFT_X,
                                                                     NAME_CENTER_Y);
    const std::string     shown_name   = UI::Core::Utils::fit_text  (in_painter,
                                                                     m_network_name,
                                                                     UI::Core::FontSize::BODY,
                                                                     max_name_width);
    const UI::Core::Point title_anchor = UI::Core::Utils::make_point(TITLE_X,
                                                                     TITLE_CENTER_Y);
    const char*           title_ptr    = m_is_success ? "Connected"
                                                      : "Not connected";

    if (m_is_link_lost)
    {
        title_ptr = "Link lost";
    }

    in_painter.fill_circle(dot_center,
                           DOT_RADIUS,
                           dot_color);
    in_painter.draw_text  (title_ptr,
                           title_anchor,
                           UI::Core::FontSize::TITLE,
                           UI::Core::TextAlign::LEFT,
                           UI::Core::Theme::COLOR_TEXT);
    in_painter.draw_text  (shown_name.c_str(),
                           name_anchor,
                           UI::Core::FontSize::BODY,
                           UI::Core::TextAlign::LEFT,
                           UI::Core::Theme::COLOR_TEXT_DIM);

    if (m_is_success)
    {
        draw_success_details(in_painter);
    }
    else
    {
        draw_failure_details(in_painter);
    }
}

void PCStats::Device::Wifi::UIViews::ConnectionResultView::draw_detail(UI::Core::IPainter& in_painter,
                                                                       const char*         in_label_ptr,
                                                                       const std::string&  in_value,
                                                                       const int32_t       in_center_y)
{
    const UI::Core::Point label_anchor = UI::Core::Utils::make_point(LEFT_X,
                                                                     in_center_y);
    const UI::Core::Point value_anchor = UI::Core::Utils::make_point(LEFT_X + FULL_WIDTH,
                                                                     in_center_y);

    in_painter.draw_text(in_label_ptr,
                         label_anchor,
                         UI::Core::FontSize::SMALL,
                         UI::Core::TextAlign::LEFT,
                         UI::Core::Theme::COLOR_TEXT_DIM);
    in_painter.draw_text(in_value.c_str(),
                         value_anchor,
                         UI::Core::FontSize::BODY,
                         UI::Core::TextAlign::RIGHT,
                         UI::Core::Theme::COLOR_TEXT);
}

void PCStats::Device::Wifi::UIViews::ConnectionResultView::draw_failure_details(UI::Core::IPainter& in_painter) const
{
    const UI::Core::Point reason_anchor = UI::Core::Utils::make_point(LEFT_X,
                                                                      FIRST_ROW_Y);
    const char* const     reason_ptr    = m_is_link_lost ? "Reconnecting\xE2\x80\xA6"
                                                         : get_reason_text(m_reason);

    in_painter.draw_text(reason_ptr,
                         reason_anchor,
                         UI::Core::FontSize::BODY,
                         UI::Core::TextAlign::LEFT,
                         UI::Core::Theme::COLOR_TEXT);
}

void PCStats::Device::Wifi::UIViews::ConnectionResultView::draw_success_details(UI::Core::IPainter& in_painter) const
{
    constexpr int32_t SECOND_ROW_Y = 144;

    const std::string signal_text = std::to_string(m_rssi_dbm) +
                                    " dBm";

    draw_detail(in_painter,
                "IP address",
                m_ip_address,
                FIRST_ROW_Y);
    draw_detail(in_painter,
                "Signal",
                signal_text,
                SECOND_ROW_Y);
}

const char* PCStats::Device::Wifi::UIViews::ConnectionResultView::get_reason_text(const Wifi::WifiFailureReason in_reason)
{
    const char* result_ptr = nullptr;

    switch (in_reason)
    {
        case Wifi::WifiFailureReason::AUTHENTICATION:
        {
            result_ptr = "The password is probably wrong.";

            break;
        }

        case Wifi::WifiFailureReason::NETWORK_NOT_FOUND:
        {
            result_ptr = "The network was not found.";

            break;
        }

        case Wifi::WifiFailureReason::OTHER:
        {
            result_ptr = "The connection failed.";

            break;
        }

        case Wifi::WifiFailureReason::TIMEOUT:
        {
            result_ptr = "The network did not answer.";

            break;
        }

        default:
        {
            ::abort();
        }
    }

    return result_ptr;
}

void PCStats::Device::Wifi::UIViews::ConnectionResultView::invalidate_screen()
{
    const UI::Core::Rect screen_rect = UI::Core::Utils::make_rect(0,
                                                                  0,
                                                                  UI::Core::Theme::SCREEN_WIDTH,
                                                                  UI::Core::Theme::SCREEN_HEIGHT);

    invalidate(screen_rect);
}

void PCStats::Device::Wifi::UIViews::ConnectionResultView::show_failure(const std::string&            in_network_name,
                                                                        const Wifi::WifiFailureReason in_reason,
                                                                        const bool                    in_offers_password_edit)
{
    m_is_link_lost = false;
    m_is_success   = false;
    m_network_name = in_network_name;
    m_reason       = in_reason;

    m_done_button.set_visible  (/* in_is_visible */ false);
    m_remedy_button.set_label  (in_offers_password_edit ? "Edit password"
                                                        : "Retry");
    m_remedy_button.set_visible(/* in_is_visible */ true);

    invalidate_screen();
}

void PCStats::Device::Wifi::UIViews::ConnectionResultView::show_link_lost(const std::string& in_network_name)
{
    m_is_link_lost = true;
    m_is_success   = false;
    m_network_name = in_network_name;

    m_done_button.set_visible  (/* in_is_visible */ true);
    m_remedy_button.set_visible(/* in_is_visible */ false);

    invalidate_screen();
}

void PCStats::Device::Wifi::UIViews::ConnectionResultView::show_success(const std::string& in_network_name,
                                                                        const std::string& in_ip_address,
                                                                        const int32_t      in_rssi_dbm)
{
    m_ip_address   = in_ip_address;
    m_is_link_lost = false;
    m_is_success   = true;
    m_network_name = in_network_name;
    m_rssi_dbm     = in_rssi_dbm;

    m_done_button.set_visible  (/* in_is_visible */ true);
    m_remedy_button.set_visible(/* in_is_visible */ false);

    invalidate_screen();
}
