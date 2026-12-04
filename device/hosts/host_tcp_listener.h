#pragma once

#include <cstdint>
#include <string>

#include "../../protocol/utils.h"

namespace PCStats::Device::Hosts
{
    // Accepts the connections PCs open to the board; never waits.
    class HostTcpListener
    {
    public:
        HostTcpListener ();
        ~HostTcpListener();

        HostTcpListener           (const HostTcpListener&) = delete;
        HostTcpListener& operator=(const HostTcpListener&) = delete;

        void close_listener();
        // Zero while closed.
        uint16_t get_port() const;
        bool     is_open () const;
        bool     open    (const std::string& in_ip_address,
                          const uint16_t     in_port);
        // The socket of a PC that has connected; it is the caller's from then on. False if none is waiting.
        bool poll_connection(intptr_t* out_socket_ptr);

    private:
        intptr_t m_socket = Protocol::Utils::NO_SOCKET;
    };
}
