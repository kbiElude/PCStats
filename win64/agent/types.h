#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include "../../protocol/types.h"

namespace PCStats::Win64::Agent
{
    enum class AgentState
    {
        CONNECTED,
        CONNECTING,
        SEARCHING,
        STOPPED
    };

    // The stats this PC offers. The values go over the wire.
    enum class StatId
    {
        COMMITTED  = 1,
        CPU_CORES  = 2,
        CPU_TOTAL  = 3,
        DISK       = 5,
        GPU_LOAD   = 6,
        GPU_MEMORY = 7,
        NETWORK    = 8,
        PHYSICAL   = 4,
        PROCESSES  = 9
    };

    // Where the board is looked for.
    struct AgentSettings
    {
        // Empty: the network is searched.
        std::string board_ip_address;
        // Only used with an address.
        uint16_t    board_tcp_port          = Protocol::WireFormat::BOARD_TCP_PORT;
        // Empty: every network this PC is on.
        std::string discovery_ip_address;
        uint16_t    discovery_port          = Protocol::WireFormat::DISCOVERY_UDP_PORT;
        // The list names the programs running on this PC, which not everyone wants shown.
        bool        is_process_list_enabled = true;
    };

    struct AgentStatus
    {
        // Of the board last connected to, or being connected to.
        std::string board_ip_address;
        // Why there is no connection; empty while there is one.
        std::string last_error;
        uint32_t    n_batches_sent    = 0;
        // Left out because the link had not taken the one before.
        uint32_t    n_batches_skipped = 0;
        // Zero until the board has asked.
        uint32_t    sample_rate_hz    = 0;
        AgentState  state             = AgentState::STOPPED;
    };

    struct BoardAddress
    {
        std::string ip_address;
        uint16_t    tcp_port = 0;
    };

    // One process, as Windows reports it.
    struct ProcessReading
    {
        // Tells apart processes which had the same id one after another.
        uint64_t    create_time     = 0;
        std::string name;
        uint64_t    n_private_bytes = 0;
        // Since the process started, in units of 100 ns.
        uint64_t    processor_time  = 0;
    };

    struct ProgramUsage
    {
        float       cpu_percent = 0.0f;
        float       memory_mb   = 0.0f;
        std::string name;
    };

    // What a device has moved: read or received, and written or sent.
    struct TransferCounts
    {
        uint64_t n_incoming_bytes = 0;
        uint64_t n_outgoing_bytes = 0;
    };

    typedef std::vector<Protocol::StatSample>  StatSampleVec;
    // By device.
    typedef std::map<uint64_t, TransferCounts> TransferCountMap;
}
