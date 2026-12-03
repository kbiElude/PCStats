#pragma once

#include "../ui/screens/i_screen.h"
#include "types.h"

namespace PCStats::Device::Mockup
{
    class NetworkListMockup : public UI::Screens::IScreen
    {
    public:
        void draw(UI::Core::IPainter& in_painter) const override;

    private:
        static void draw_header     (UI::Core::IPainter&  in_painter);
        static void draw_lock       (UI::Core::IPainter&  in_painter,
                                     const int32_t        in_center_y);
        static void draw_row        (UI::Core::IPainter&  in_painter,
                                     const SampleNetwork& in_network,
                                     const int32_t        in_top_y);
        static void draw_signal_bars(UI::Core::IPainter&  in_painter,
                                     const uint32_t       in_n_bars,
                                     const int32_t        in_center_y);
    };
}
