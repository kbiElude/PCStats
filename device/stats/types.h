#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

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

    // How a stat is displayed.
    enum class StatKind
    {
        // One column per value.
        BARS,
        // One line per channel over time.
        GRAPH,
        // Named rows under named columns.
        TABLE
    };

    typedef std::vector<std::string> StringVec;
    typedef std::vector<float>       ValueVec;

    // One list of values per line of a graph, oldest first.
    typedef std::vector<ValueVec>     ChannelValuesVec;
    // Milliseconds; may be called from any thread.
    typedef std::function<uint32_t()> ClockFunc;

    struct StatDescriptor
    {
        // The lines of a graph, or the columns of a table.
        StringVec   channel_name_vec;
        uint32_t    id               = 0;
        StatKind    kind             = StatKind::GRAPH;
        // Zero: the scale follows the data.
        float       max_value        = 0.0f;
        std::string name;
        std::string unit;
    };

    typedef std::vector<StatDescriptor> StatDescriptorVec;

    // What a PC says about itself.
    struct HostDescriptor
    {
        // Never zero.
        uint32_t          id = 0;
        std::string       name;
        StatDescriptorVec stat_vec;
    };

    struct HostRecord
    {
        HostDescriptor descriptor;
        // Nothing has been heard for a while.
        bool           is_stale      = false;
        uint32_t       last_heard_ms = 0;
    };

    typedef std::vector<HostRecord> HostRecordVec;

    struct StatSample
    {
        uint32_t  host_id = 0;
        // Tables only.
        StringVec row_name_vec;
        uint32_t  stat_id = 0;
        // Tables: row by row.
        ValueVec  value_vec;
    };
}
