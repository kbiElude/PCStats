#pragma once

#include <cstdint>
#include <string>

#include "../../protocol/utils.h"

namespace PCStats::Device::Hosts
{
    // Answers the PCs that search the network for the board; never waits.
    class HostUdpDiscoveryHandler
    {
    public:
        HostUdpDiscoveryHandler ();
        ~HostUdpDiscoveryHandler();

        HostUdpDiscoveryHandler           (const HostUdpDiscoveryHandler&) = delete;
        HostUdpDiscoveryHandler& operator=(const HostUdpDiscoveryHandler&) = delete;

        // Tells whoever has asked since the last call where to connect.
        void answer_queries(const uint16_t in_tcp_port);
        void close_handler ();
        // Zero while closed.
        uint16_t get_port() const;
        bool     is_open () const;
        bool     open    (const std::string& in_ip_address,
                          const uint16_t     in_port);

    private:
        intptr_t m_socket = Protocol::Utils::NO_SOCKET;
    };
}
