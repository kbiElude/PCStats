#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "types.h"

namespace PCStats::Win64::Agent
{
    // Finds the board by asking the network.
    class BoardUdpDiscoveryHandler
    {
    public:
        BoardUdpDiscoveryHandler ();
        ~BoardUdpDiscoveryHandler();

        BoardUdpDiscoveryHandler           (const BoardUdpDiscoveryHandler&) = delete;
        BoardUdpDiscoveryHandler& operator=(const BoardUdpDiscoveryHandler&) = delete;

        // Asks once and waits for an answer no longer than the limit.
        bool find_board(const AgentSettings& in_settings,
                        const uint32_t       in_time_limit_ms,
                        BoardAddress*        out_address_ptr);

    private:
        typedef std::vector<std::string> AddressVec;

        // The broadcast address of every network this PC is on.
        static AddressVec get_broadcast_addresses();
        static void       send_query             (const intptr_t     in_socket,
                                                  const std::string& in_ip_address,
                                                  const uint16_t     in_port);
    };
}
