#include "network_list_mockup.h"

#include "../ui/core/theme.h"
#include "../ui/core/utils.h"
#include "utils.h"

void PCStats::Device::Mockup::NetworkListMockup::draw(UI::Core::IPainter& in_painter) const
{
    static const SampleNetwork SAMPLE_NETWORK_ARRAY[] =
    {
        {true,  4, "HomeNet"},
        {true,  3, "Office-2G"},
        {false, 2, "Zażółć Café"},
        {true,  1, "Neighbour"},
    };

    int32_t top_y = UI::Core::Theme::HEADER_HEIGHT;

    draw_header(in_painter);

    for (const SampleNetwork& network : SAMPLE_NETWORK_ARRAY)
    {
        draw_row(in_painter,
                 network,
                 top_y);

        top_y += UI::Core::Theme::LIST_ROW_HEIGHT;
    }
}

void PCStats::Device::Mockup::NetworkListMockup::draw_header(UI::Core::IPainter& in_painter)
{
    constexpr int32_t RESCAN_HEIGHT = 32;
    constexpr int32_t RESCAN_WIDTH  = 80;

    const UI::Core::Rect  rescan_rect  = UI::Core::Utils::make_rect (UI::Core::Theme::SCREEN_WIDTH - RESCAN_WIDTH - 8,
                                                                     (UI::Core::Theme::HEADER_HEIGHT - RESCAN_HEIGHT) / 2,
                                                                     RESCAN_WIDTH,
                                                                     RESCAN_HEIGHT);
    const UI::Core::Point title_anchor = UI::Core::Utils::make_point(UI::Core::Theme::MARGIN,
                                                                     UI::Core::Theme::HEADER_HEIGHT / 2);

    in_painter.draw_text("Wi-Fi networks",
                         title_anchor,
                         UI::Core::FontSize::TITLE,
                         UI::Core::TextAlign::LEFT,
                         UI::Core::Theme::COLOR_TEXT);
    Utils::draw_button  (in_painter,
                         rescan_rect,
                         "Rescan",
                         UI::Core::FontSize::SMALL,
                         UI::Core::Theme::COLOR_SURFACE_RAISED,
                         UI::Core::Theme::COLOR_TEXT);
}

void PCStats::Device::Mockup::NetworkListMockup::draw_lock(UI::Core::IPainter& in_painter,
                                                           const int32_t       in_center_y)
{
    constexpr int32_t LEFT_X = 254;

    const UI::Core::Rect body_rect    = UI::Core::Utils::make_rect(LEFT_X,
                                                                   in_center_y - 1,
                                                                   12,
                                                                   9);
    const UI::Core::Rect shackle_rect = UI::Core::Utils::make_rect(LEFT_X + 2,
                                                                   in_center_y - 8,
                                                                   8,
                                                                   10);
    const UI::Core::Rect hole_rect    = UI::Core::Utils::make_rect(LEFT_X + 4,
                                                                   in_center_y - 6,
                                                                   4,
                                                                   6);

    in_painter.fill_round_rect(shackle_rect,
                               4,
                               UI::Core::Theme::COLOR_TEXT_DIM);
    in_painter.fill_rect      (hole_rect,
                               UI::Core::Theme::COLOR_BACKGROUND);
    in_painter.fill_round_rect(body_rect,
                               2,
                               UI::Core::Theme::COLOR_TEXT_DIM);
}

void PCStats::Device::Mockup::NetworkListMockup::draw_row(UI::Core::IPainter&  in_painter,
                                                          const SampleNetwork& in_network,
                                                          const int32_t        in_top_y)
{
    const int32_t         center_y       = in_top_y + UI::Core::Theme::LIST_ROW_HEIGHT / 2;
    const UI::Core::Point name_anchor    = UI::Core::Utils::make_point(UI::Core::Theme::MARGIN,
                                                                       center_y);
    const UI::Core::Rect  separator_rect = UI::Core::Utils::make_rect (UI::Core::Theme::MARGIN,
                                                                       in_top_y,
                                                                       UI::Core::Theme::SCREEN_WIDTH - 2 * UI::Core::Theme::MARGIN,
                                                                       1);

    in_painter.fill_rect(separator_rect,
                         UI::Core::Theme::COLOR_SURFACE_RAISED);
    in_painter.draw_text(in_network.name_ptr,
                         name_anchor,
                         UI::Core::FontSize::BODY,
                         UI::Core::TextAlign::LEFT,
                         UI::Core::Theme::COLOR_TEXT);

    if (in_network.is_secured)
    {
        draw_lock(in_painter,
                  center_y);
    }

    draw_signal_bars(in_painter,
                     in_network.n_signal_bars,
                     center_y);
}

void PCStats::Device::Mockup::NetworkListMockup::draw_signal_bars(UI::Core::IPainter& in_painter,
                                                                  const uint32_t      in_n_bars,
                                                                  const int32_t       in_center_y)
{
    constexpr int32_t  BAR_PITCH   = 6;
    constexpr int32_t  BAR_STEP    = 4;
    constexpr int32_t  BAR_WIDTH   = 4;
    constexpr int32_t  BOTTOM_OFF  = 8;
    constexpr int32_t  LEFT_X      = 282;
    constexpr uint32_t N_ALL_BARS  = 4;

    for (uint32_t n_bar = 0; n_bar < N_ALL_BARS; n_bar++)
    {
        const uint32_t color  = (n_bar < in_n_bars) ? UI::Core::Theme::COLOR_TEXT
                                                    : UI::Core::Theme::COLOR_SURFACE_RAISED;
        const int32_t  height = BAR_STEP * static_cast<int32_t>(n_bar + 1);
        const int32_t  x      = LEFT_X + BAR_PITCH * static_cast<int32_t>(n_bar);

        const UI::Core::Rect bar_rect = UI::Core::Utils::make_rect(x,
                                                                   in_center_y + BOTTOM_OFF - height,
                                                                   BAR_WIDTH,
                                                                   height);

        in_painter.fill_rect(bar_rect,
                             color);
    }
}
