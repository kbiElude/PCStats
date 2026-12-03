#pragma once

#include <M5GFX.h>

#include "../screens/i_screen.h"
#include "canvas_painter.h"
#include "dirty_region_list.h"
#include "font_set.h"
#include "types.h"

namespace PCStats::Device::UI::Core
{
    // Draws a screen through one canvas a strip high, to the display or to a sink.
    class ScreenRenderer
    {
    public:
        explicit ScreenRenderer(const FontSet& in_font_set);

        void capture(const UI::Screens::IScreen& in_screen,
                     const FrameChunkSink&       in_sink_func);
        // Reads back what the panel holds, so the transfer to it is covered too.
        void capture_panel(const FrameChunkSink&       in_sink_func);
        bool init         ();
        void render       (const UI::Screens::IScreen& in_screen);
        // Redraws only the strips that overlap a dirty area.
        void render_changes(const UI::Screens::IScreen& in_screen,
                            const DirtyRegionList&      in_dirty);

    private:
        void draw_strip(const UI::Screens::IScreen& in_screen,
                        const int32_t               in_top_y);
        void push_strip(const UI::Screens::IScreen& in_screen,
                        const int32_t               in_top_y);

        M5Canvas      m_canvas;
        CanvasPainter m_painter;
    };
}
