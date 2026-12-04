#pragma once

#include <cstdint>
#include <string>

#include "../../protocol/types.h"

namespace PCStats::Device::Hosts
{
    // Where the board can be reached by PCs.
    struct HostNetworkSettings
    {
        // All of the board's addresses.
        std::string bind_ip_address = "0.0.0.0";
        // Port zero: any free one.
        uint16_t    discovery_port  = Protocol::WireFormat::DISCOVERY_UDP_PORT;
        uint16_t    tcp_port        = Protocol::WireFormat::BOARD_TCP_PORT;
    };
}
