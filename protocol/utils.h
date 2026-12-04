#pragma once

#include <cstdint>
#include <string>

namespace PCStats::Protocol::Utils
{
    // Stands for no socket.
    constexpr intptr_t NO_SOCKET = -1;

    // A socket of the given kind, bound to the address, that never waits; NO_SOCKET on failure. Port zero: any.
    intptr_t open_bound_socket(const int          in_type,
                               const std::string& in_ip_address,
                               const uint16_t     in_port);
    void     close_socket     (const intptr_t     in_socket);
    // Zero on failure.
    uint16_t get_bound_port  (const intptr_t in_socket);
    bool     set_non_blocking(const intptr_t in_socket);
    // Sockets are usable between the two calls. The calls nest.
    void start_sockets();
    void stop_sockets ();
    // Whether the last socket call failed only because it would have had to wait.
    bool would_block();
}
