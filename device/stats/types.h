#pragma once

#include <cstdint>
#include <functional>
#include <vector>

#include "../../protocol/types.h"

namespace PCStats::Device::Stats
{
    // Used as an index; a tap on the graph steps through them in this order.
    enum class GraphSpan
    {
        TEN_SECONDS,
        ONE_MINUTE,
        FIVE_MINUTES
    };

    // The made-up PCs.
    enum class MockHost
    {
        DESKTOP,
        LAPTOP,
        SERVER
    };

    // One list of values per line of a graph, oldest first.
    typedef std::vector<Protocol::ValueVec> ChannelValuesVec;
    // Milliseconds; may be called from any thread.
    typedef std::function<uint32_t()>       ClockFunc;

    struct HostRecord
    {
        Protocol::HostDescriptor descriptor;
        // Nothing has been heard for a while.
        bool                     is_stale      = false;
        uint32_t                 last_heard_ms = 0;
    };

    typedef std::vector<HostRecord> HostRecordVec;
}
