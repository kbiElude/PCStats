#pragma once

#include <M5GFX.h>

#include "../screens/i_screen.h"
#include "canvas_painter.h"
#include "dirty_region_list.h"
#include "font_set.h"
#include "types.h"

namespace PCStats::Device::UI::Core
{
    // Draws a screen piece by piece, none taller than a strip, to the display or to a sink. The canvas takes the
    // shape of each piece, so that its pixels lie together and can be sent in one background transfer. One buffer
    // is drawn into while the other is being sent.
    class ScreenRenderer
    {
    public:
        explicit ScreenRenderer(const FontSet& in_font_set);
        ~ScreenRenderer();

        void capture(const UI::Screens::IScreen& in_screen,
                     const FrameChunkSink&       in_sink_func);
        // Reads back what the panel holds, so the transfer to it is covered too.
        void capture_panel(const FrameChunkSink&       in_sink_func);
        bool init         ();
        void render       (const UI::Screens::IScreen& in_screen);
        // Redraws and sends only what is dirty, rounded up to one rectangle per strip.
        void render_changes(const UI::Screens::IScreen& in_screen,
                            const DirtyRegionList&      in_dirty);

    private:
        void draw_area(const UI::Screens::IScreen& in_screen,
                       const Rect&                 in_area);
        void push_area(const UI::Screens::IScreen& in_screen,
                       const Rect&                 in_area);

        static Rect make_strip_rect(const int32_t in_top_y);

        static constexpr uint32_t N_BUFFERS = 2;

        uint16_t*     m_buffer_ptr_array[N_BUFFERS] = {};
        M5Canvas      m_canvas;
        // The buffer drawn into next.
        uint32_t      m_n_buffer                    = 0;
        CanvasPainter m_painter;
    };
}
