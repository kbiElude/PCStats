#pragma once

#include <cstdint>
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
        COMMITTED = 1,
        CPU_CORES = 2,
        CPU_TOTAL = 3,
        PHYSICAL  = 4
    };

    // Where the board is looked for.
    struct AgentSettings
    {
        // Empty: the network is searched.
        std::string board_ip_address;
        // Only used with an address.
        uint16_t    board_tcp_port       = Protocol::WireFormat::BOARD_TCP_PORT;
        // Empty: every network this PC is on.
        std::string discovery_ip_address;
        uint16_t    discovery_port       = Protocol::WireFormat::DISCOVERY_UDP_PORT;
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

    typedef std::vector<Protocol::StatSample> StatSampleVec;
}
