#pragma once

#include <algorithm>
#include <cstring>
#include <string>
#include <vector>

#include "ui/core/i_painter.h"

// Draws nothing; remembers the texts it was asked to draw.
class TextRecordingPainter : public PCStats::Device::UI::Core::IPainter
{
public:
    typedef PCStats::Device::UI::Core::FontSize  FontSize;
    typedef PCStats::Device::UI::Core::Point     Point;
    typedef PCStats::Device::UI::Core::Rect      Rect;
    typedef PCStats::Device::UI::Core::TextAlign TextAlign;

    void clear_clip() override
    {
    }

    void draw_text(const char* in_text_ptr,
                   const Point&,
                   const FontSize,
                   const TextAlign,
                   const uint32_t) override
    {
        texts.push_back(in_text_ptr);
    }

    void fill_circle(const Point&,
                     const int32_t,
                     const uint32_t) override
    {
    }

    void fill_rect(const Rect&,
                   const uint32_t) override
    {
    }

    void fill_round_rect(const Rect&,
                         const int32_t,
                         const uint32_t) override
    {
    }

    int32_t get_text_width(const char* in_text_ptr,
                           const FontSize) override
    {
        return static_cast<int32_t>(std::strlen(in_text_ptr) ) * 8;
    }

    bool has_text(const std::string& in_text) const
    {
        return std::find(texts.begin(), texts.end(), in_text) != texts.end();
    }

    void set_clip(const Rect&) override
    {
    }

    std::vector<std::string> texts;
};
