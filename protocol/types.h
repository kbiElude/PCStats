#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace PCStats::Protocol
{
    enum class DecodeState
    {
        MALFORMED,
        MESSAGE,
        NEEDS_MORE,
        WRONG_VERSION
    };

    // The values go over the wire.
    enum class MessageType
    {
        ANNOUNCE        = 1,
        DISCOVERY_QUERY = 2,
        DISCOVERY_REPLY = 3,
        SAMPLE          = 4,
        SET_SAMPLE_RATE = 5
    };

    // How a stat is displayed. The values go over the wire.
    enum class StatKind
    {
        // One column per value.
        BARS,
        // One line per channel over time.
        GRAPH,
        // Named rows under named columns.
        TABLE
    };

    typedef std::vector<uint8_t>     ByteVec;
    typedef std::vector<std::string> StringVec;
    typedef std::vector<float>       ValueVec;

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

    struct StatSample
    {
        uint32_t  host_id = 0;
        // Tables only.
        StringVec row_name_vec;
        uint32_t  stat_id = 0;
        // Tables: row by row.
        ValueVec  value_vec;
    };

    // A decoded message; only the fields of its type mean something.
    struct Message
    {
        // ANNOUNCE.
        HostDescriptor descriptor;
        // SAMPLE.
        StatSample     sample;
        // SET_SAMPLE_RATE.
        uint32_t       sample_rate_hz = 0;
        // DISCOVERY_REPLY.
        uint16_t       tcp_port       = 0;
        MessageType    type           = MessageType::ANNOUNCE;
    };

    typedef std::vector<Message> MessageVec;

    // What both sides must agree on. A frame is: magic (2 bytes), version, type, payload length (4 bytes), payload;
    // numbers are little-endian, strings and lists are preceded by their length.
    struct WireFormat
    {
        // Where the board waits for PCs.
        static constexpr uint16_t BOARD_TCP_PORT      = 47801;
        static constexpr uint16_t DISCOVERY_UDP_PORT  = 47800;
        static constexpr uint16_t MAGIC               = 0x5350;
        static constexpr uint32_t N_HEADER_BYTES      = 8;
        static constexpr uint32_t N_MAX_CHANNELS      = 16;
        static constexpr uint32_t N_MAX_PAYLOAD_BYTES = 16384;
        static constexpr uint32_t N_MAX_ROWS          = 64;
        static constexpr uint32_t N_MAX_STATS         = 32;
        static constexpr uint32_t N_MAX_STRING_BYTES  = 64;
        static constexpr uint32_t N_MAX_VALUES        = 1024;
        static constexpr uint8_t  VERSION             = 1;
    };
}
