#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace PCStats::Device::Stats::UIViews
{
    // Which link the dashboard has to report as missing.
    enum class LinkNotice
    {
        NONE,
        PC_DISCONNECTED,
        WIFI_DISCONNECTED
    };

    // A piece of the line above the content, in the colour of what it describes.
    struct HeaderEntry
    {
        uint32_t    color = 0;
        std::string text;
    };

    typedef std::vector<HeaderEntry> HeaderEntryVec;
}
