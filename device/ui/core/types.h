#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>

namespace PCStats::Device::UI::Core
{
    enum class FontSize
    {
        BODY,
        SMALL,
        TITLE
    };

    enum class TextAlign
    {
        CENTER,
        LEFT,
        RIGHT
    };

    enum class TouchPhase
    {
        MOVE,
        PRESS,
        RELEASE
    };

    // Receives consecutive pieces of a frame, top to bottom (big-endian RGB565).
    typedef std::function<void(const uint8_t* in_data_ptr,
                               size_t         in_n_bytes)> FrameChunkSink;

    struct Point
    {
        int32_t x = 0;
        int32_t y = 0;
    };

    struct Rect
    {
        int32_t height = 0;
        int32_t width  = 0;
        int32_t x      = 0;
        int32_t y      = 0;
    };

    struct TouchEvent
    {
        TouchPhase phase = TouchPhase::PRESS;
        Point      position;
    };
}
