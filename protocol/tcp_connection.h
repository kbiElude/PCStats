#pragma once

#include <cstdint>
#include <string>

namespace PCStats::Protocol
{
    // One TCP link, on Windows or on the board. Once open, nothing waits. For one thread at a time.
    class TcpConnection
    {
    public:
        static constexpr intptr_t NO_SOCKET = -1;

        TcpConnection ();
        ~TcpConnection();

        TcpConnection           (const TcpConnection&) = delete;
        TcpConnection& operator=(const TcpConnection&) = delete;

        // Takes over a socket that is already connected, e.g. one just accepted.
        void attach          (const intptr_t in_socket);
        void close_connection();
        bool is_open         ()                          const;
        // Connects, waiting for no longer than the limit.
        bool open(const std::string& in_ip_address,
                  const uint16_t     in_port,
                  const uint32_t     in_time_limit_ms);
        // Takes what has arrived, possibly nothing; false once the link is gone.
        bool receive_bytes(uint8_t*       out_bytes_ptr,
                           const uint32_t in_n_max_bytes,
                           uint32_t*      out_n_received_ptr);
        // Hands over as much as there is room for, possibly nothing; false once the link is gone.
        bool send_bytes(const uint8_t* in_bytes_ptr,
                        const uint32_t in_n_bytes,
                        uint32_t*      out_n_sent_ptr);
        // How much may queue up before send_bytes() takes no more.
        void set_send_buffer_size(const uint32_t in_n_bytes);

    private:
        static void close_socket    (const intptr_t in_socket);
        static bool set_non_blocking(const intptr_t in_socket);
        static bool wait_until_open (const intptr_t in_socket,
                                     const uint32_t in_time_limit_ms);
        static bool would_block     ();

        intptr_t m_socket = NO_SOCKET;
    };
}
