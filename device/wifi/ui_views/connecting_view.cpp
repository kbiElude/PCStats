#include "connecting_view.h"

#include "../../ui/core/theme.h"
#include "../../ui/core/utils.h"

namespace PCStats::Device::Wifi::UIViews
{
    static constexpr int32_t BAR_HEIGHT       = 6;
    static constexpr int32_t BAR_LEFT_X       = 40;
    static constexpr int32_t BAR_TOP_Y        = 132;
    static constexpr int32_t BAR_WIDTH        = 240;
    static constexpr int32_t CANCEL_TOP_Y     = 180;
    static constexpr int32_t CANCEL_WIDTH     = 128;
    static constexpr int32_t CENTER_X         = 160;
    static constexpr int32_t SECONDS_CENTER_Y = 158;
}

PCStats::Device::Wifi::UIViews::ConnectingView::ConnectingView(IConnectingViewListener& in_listener)
    :m_cancel_button(UI::Core::Utils::make_rect(CENTER_X - CANCEL_WIDTH / 2,
                                                CANCEL_TOP_Y,
                                                CANCEL_WIDTH,
                                                UI::Core::Theme::BUTTON_HEIGHT),
                     /* in_touch_padding */ 0,
                     "Cancel",
                     {UI::Core::Theme::COLOR_SURFACE_RAISED,
                      /* has_preview */ false,
                      UI::Core::FontSize::BODY,
                      UI::Core::Theme::COLOR_SURFACE_RAISED_PRESSED,
                      UI::Core::Theme::COLOR_TEXT},
                     [this] { m_listener.on_cancel_requested(); }),
     m_listener     (in_listener)
{
    add_widget(&m_cancel_button);
}

void PCStats::Device::Wifi::UIViews::ConnectingView::draw_content(UI::Core::IPainter& in_painter) const
{
    constexpr int32_t NAME_CENTER_Y  = 98;
    constexpr int32_t TITLE_CENTER_Y = 56;

    const int32_t max_name_width = UI::Core::Theme::SCREEN_WIDTH - 2 * UI::Core::Theme::MARGIN;

    const UI::Core::Rect  filled_rect    = UI::Core::Utils::make_rect (BAR_LEFT_X,
                                                                       BAR_TOP_Y,
                                                                       m_filled_width,
                                                                       BAR_HEIGHT);
    const UI::Core::Point name_anchor    = UI::Core::Utils::make_point(CENTER_X,
                                                                       NAME_CENTER_Y);
    const UI::Core::Point seconds_anchor = UI::Core::Utils::make_point(CENTER_X,
                                                                       SECONDS_CENTER_Y);
    const std::string     seconds_text   = std::to_string(m_n_elapsed_s) +
                                           " s of "                      +
                                           std::to_string(m_n_limit_s)   +
                                           " s";
    const std::string     shown_name     = UI::Core::Utils::fit_text  (in_painter,
                                                                       m_network_name,
                                                                       UI::Core::FontSize::BODY,
                                                                       max_name_width);
    const UI::Core::Point title_anchor   = UI::Core::Utils::make_point(CENTER_X,
                                                                       TITLE_CENTER_Y);
    const UI::Core::Rect  track_rect     = UI::Core::Utils::make_rect (BAR_LEFT_X,
                                                                       BAR_TOP_Y,
                                                                       BAR_WIDTH,
                                                                       BAR_HEIGHT);

    in_painter.draw_text      ("Connecting",
                               title_anchor,
                               UI::Core::FontSize::TITLE,
                               UI::Core::TextAlign::CENTER,
                               UI::Core::Theme::COLOR_TEXT);
    in_painter.draw_text      (shown_name.c_str(),
                               name_anchor,
                               UI::Core::FontSize::BODY,
                               UI::Core::TextAlign::CENTER,
                               UI::Core::Theme::COLOR_TEXT_DIM);
    in_painter.fill_round_rect(track_rect,
                               BAR_HEIGHT / 2,
                               UI::Core::Theme::COLOR_SURFACE_RAISED);

    if (m_filled_width > 0)
    {
        in_painter.fill_round_rect(filled_rect,
                                   BAR_HEIGHT / 2,
                                   UI::Core::Theme::COLOR_ACCENT);
    }

    in_painter.draw_text(seconds_text.c_str(),
                         seconds_anchor,
                         UI::Core::FontSize::SMALL,
                         UI::Core::TextAlign::CENTER,
                         UI::Core::Theme::COLOR_TEXT_DIM);
}

PCStats::Device::UI::Core::Rect PCStats::Device::Wifi::UIViews::ConnectingView::make_progress_rect()
{
    // The bar and the seconds below it.
    constexpr int32_t SECONDS_HALF_HEIGHT = 12;

    return UI::Core::Utils::make_rect(BAR_LEFT_X,
                                      BAR_TOP_Y,
                                      BAR_WIDTH,
                                      SECONDS_CENTER_Y + SECONDS_HALF_HEIGHT - BAR_TOP_Y);
}

void PCStats::Device::Wifi::UIViews::ConnectingView::show_network_name(const std::string& in_name)
{
    const UI::Core::Rect screen_rect = UI::Core::Utils::make_rect(0,
                                                                  0,
                                                                  UI::Core::Theme::SCREEN_WIDTH,
                                                                  UI::Core::Theme::SCREEN_HEIGHT);

    m_network_name = in_name;

    invalidate(screen_rect);
}

void PCStats::Device::Wifi::UIViews::ConnectingView::show_progress(const uint32_t in_elapsed_ms,
                                                                   const uint32_t in_time_limit_ms)
{
    constexpr uint32_t MS_PER_S   = 1000;
    constexpr int32_t  WIDTH_STEP = 4;

    // The bar grows in steps, so that most loops have nothing to redraw.
    const int32_t  exact_width  = static_cast<int32_t>(BAR_WIDTH * in_elapsed_ms / in_time_limit_ms);
    const int32_t  filled_width = exact_width - exact_width % WIDTH_STEP;
    const uint32_t n_elapsed_s  = in_elapsed_ms    / MS_PER_S;
    const uint32_t n_limit_s    = in_time_limit_ms / MS_PER_S;

    const bool has_changed = filled_width != m_filled_width ||
                             n_elapsed_s  != m_n_elapsed_s  ||
                             n_limit_s    != m_n_limit_s;

    if (has_changed)
    {
        const UI::Core::Rect progress_rect = make_progress_rect();

        m_filled_width = filled_width;
        m_n_elapsed_s  = n_elapsed_s;
        m_n_limit_s    = n_limit_s;

        invalidate(progress_rect);
    }
}
