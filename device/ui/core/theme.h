#pragma once

#include <cstdint>

namespace PCStats::Device::UI::Core
{
    // Every shared colour (RGB888), size and spacing of the UI.
    class Theme
    {
    public:
        static const uint32_t COLOR_ACCENT;
        static const uint32_t COLOR_ACCENT_PRESSED;
        static const uint32_t COLOR_BACKGROUND;
        static const uint32_t COLOR_FAILURE;
        // Under a single graph line.
        static const uint32_t COLOR_GRAPH_FILL;
        static const uint32_t COLOR_ON_ACCENT;
        static const uint32_t COLOR_SECOND_SERIES;
        static const uint32_t COLOR_SUCCESS;
        static const uint32_t COLOR_SURFACE;
        static const uint32_t COLOR_SURFACE_PRESSED;
        static const uint32_t COLOR_SURFACE_RAISED;
        static const uint32_t COLOR_SURFACE_RAISED_PRESSED;
        static const uint32_t COLOR_TEXT;
        static const uint32_t COLOR_TEXT_DIM;

        static const int32_t BUTTON_HEIGHT;
        static const int32_t CORNER_RADIUS;
        static const int32_t HEADER_HEIGHT;
        static const int32_t LIST_ROW_HEIGHT;
        static const int32_t MARGIN;
        static const int32_t SCREEN_HEIGHT;
        static const int32_t SCREEN_WIDTH;
    };
}
