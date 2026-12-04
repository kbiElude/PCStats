#include "tcp_connection.h"

#ifdef _WIN32
    #ifndef NOMINMAX
        #define NOMINMAX
    #endif
    #ifndef WIN32_LEAN_AND_MEAN
        #define WIN32_LEAN_AND_MEAN
    #endif

    #include <winsock2.h>
    #include <ws2tcpip.h>
#else
    #include <errno.h>
    #include <lwip/sockets.h>
#endif

namespace PCStats::Protocol
{
#ifdef _WIN32
    typedef SOCKET    NativeSocket;
    typedef int       OptionLength;
#else
    typedef int       NativeSocket;
    typedef socklen_t OptionLength;
#endif
}

PCStats::Protocol::TcpConnection::TcpConnection()
{
#ifdef _WIN32
    // Counted by Windows, so every connection may ask.
    WSADATA data;

    WSAStartup(MAKEWORD(2, 2),
               &data);
#endif
}

PCStats::Protocol::TcpConnection::~TcpConnection()
{
    close_connection();

#ifdef _WIN32
    WSACleanup();
#endif
}

void PCStats::Protocol::TcpConnection::attach(const intptr_t in_socket)
{
    const int is_enabled = 1;

    close_connection();

    const bool is_ready = set_non_blocking(in_socket);

    if (is_ready)
    {
        // Samples are small and must not wait for company.
        setsockopt(static_cast<NativeSocket>(in_socket),
                   IPPROTO_TCP,
                   TCP_NODELAY,
                   reinterpret_cast<const char*>(&is_enabled),
                   sizeof(is_enabled) );

        m_socket = in_socket;
    }
    else
    {
        close_socket(in_socket);
    }
}

void PCStats::Protocol::TcpConnection::close_connection()
{
    if (m_socket != NO_SOCKET)
    {
        close_socket(m_socket);

        m_socket = NO_SOCKET;
    }
}

void PCStats::Protocol::TcpConnection::close_socket(const intptr_t in_socket)
{
#ifdef _WIN32
    closesocket(static_cast<NativeSocket>(in_socket) );
#else
    close(static_cast<NativeSocket>(in_socket) );
#endif
}

bool PCStats::Protocol::TcpConnection::is_open() const
{
    return (m_socket != NO_SOCKET);
}

bool PCStats::Protocol::TcpConnection::open(const std::string& in_ip_address,
                                            const uint16_t     in_port,
                                            const uint32_t     in_time_limit_ms)
{
    sockaddr_in address      = {};
    bool        is_connected = false;
    intptr_t    new_socket   = NO_SOCKET;

    close_connection();

    address.sin_family = AF_INET;
    address.sin_port   = htons(in_port);

    const bool is_address_valid = (inet_pton(AF_INET,
                                             in_ip_address.c_str(),
                                             &address.sin_addr) == 1);

    if (is_address_valid)
    {
        new_socket = static_cast<intptr_t>(socket(AF_INET,
                                                  SOCK_STREAM,
                                                  IPPROTO_TCP) );
    }

    if (new_socket != NO_SOCKET)
    {
        const bool is_ready = set_non_blocking(new_socket);

        if (is_ready)
        {
            const bool is_immediate = (connect(static_cast<NativeSocket>(new_socket),
                                               reinterpret_cast<const sockaddr*>(&address),
                                               sizeof(address) ) == 0);

            if (is_immediate)
            {
                is_connected = true;
            }
            else
            {
                const bool is_in_progress = would_block();

                if (is_in_progress)
                {
                    is_connected = wait_until_open(new_socket,
                                                   in_time_limit_ms);
                }
            }
        }

        if (is_connected)
        {
            attach(new_socket);
        }
        else
        {
            close_socket(new_socket);
        }
    }

    return is_open();
}

bool PCStats::Protocol::TcpConnection::receive_bytes(uint8_t*       out_bytes_ptr,
                                                     const uint32_t in_n_max_bytes,
                                                     uint32_t*      out_n_received_ptr)
{
    *out_n_received_ptr = 0;

    if (m_socket       != NO_SOCKET &&
        in_n_max_bytes >  0)
    {
        const int n_received = static_cast<int>(recv(static_cast<NativeSocket>(m_socket),
                                                     reinterpret_cast<char*>(out_bytes_ptr),
                                                     static_cast<int>(in_n_max_bytes),
                                                     0) );

        if (n_received > 0)
        {
            *out_n_received_ptr = static_cast<uint32_t>(n_received);
        }
        else
        {
            // Zero: the other side has closed.
            bool is_lost = (n_received == 0);

            if (is_lost == false)
            {
                const bool is_just_idle = would_block();

                is_lost = (is_just_idle == false);
            }

            if (is_lost)
            {
                close_connection();
            }
        }
    }

    return is_open();
}

bool PCStats::Protocol::TcpConnection::send_bytes(const uint8_t* in_bytes_ptr,
                                                  const uint32_t in_n_bytes,
                                                  uint32_t*      out_n_sent_ptr)
{
    *out_n_sent_ptr = 0;

    if (m_socket   != NO_SOCKET &&
        in_n_bytes >  0)
    {
        const int n_sent = static_cast<int>(send(static_cast<NativeSocket>(m_socket),
                                                 reinterpret_cast<const char*>(in_bytes_ptr),
                                                 static_cast<int>(in_n_bytes),
                                                 0) );

        if (n_sent >= 0)
        {
            *out_n_sent_ptr = static_cast<uint32_t>(n_sent);
        }
        else
        {
            const bool is_just_full = would_block();

            if (is_just_full == false)
            {
                close_connection();
            }
        }
    }

    return is_open();
}

bool PCStats::Protocol::TcpConnection::set_non_blocking(const intptr_t in_socket)
{
#ifdef _WIN32
    u_long is_enabled = 1;

    return ioctlsocket(static_cast<NativeSocket>(in_socket),
                       FIONBIO,
                       &is_enabled) == 0;
#else
    const NativeSocket native_socket = static_cast<NativeSocket>(in_socket);
    const int          flags         = fcntl(native_socket,
                                             F_GETFL,
                                             0);

    return fcntl(native_socket,
                 F_SETFL,
                 flags | O_NONBLOCK) == 0;
#endif
}

void PCStats::Protocol::TcpConnection::set_send_buffer_size(const uint32_t in_n_bytes)
{
    if (m_socket != NO_SOCKET)
    {
        const int n_bytes = static_cast<int>(in_n_bytes);

        setsockopt(static_cast<NativeSocket>(m_socket),
                   SOL_SOCKET,
                   SO_SNDBUF,
                   reinterpret_cast<const char*>(&n_bytes),
                   sizeof(n_bytes) );
    }
}

bool PCStats::Protocol::TcpConnection::wait_until_open(const intptr_t in_socket,
                                                       const uint32_t in_time_limit_ms)
{
    constexpr uint32_t MS_PER_S  = 1000;
    constexpr uint32_t US_PER_MS = 1000;

    const NativeSocket native_socket = static_cast<NativeSocket>(in_socket);
    int                error         = 0;
    OptionLength       error_length  = sizeof(error);
    fd_set             failed_set;
    timeval            time_limit    = {};
    fd_set             writable_set;
    bool               result        = false;

    time_limit.tv_sec  = in_time_limit_ms / MS_PER_S;
    time_limit.tv_usec = (in_time_limit_ms % MS_PER_S) * US_PER_MS;

    FD_ZERO(&failed_set);
    FD_ZERO(&writable_set);
    FD_SET (native_socket,
            &failed_set);
    FD_SET (native_socket,
            &writable_set);

    const int n_ready = select(static_cast<int>(native_socket) + 1,
                               nullptr,
                               &writable_set,
                               &failed_set,
                               &time_limit);

    if (n_ready > 0)
    {
        // A refused connection reports readiness too; the error tells.
        const bool has_status = (getsockopt(native_socket,
                                            SOL_SOCKET,
                                            SO_ERROR,
                                            reinterpret_cast<char*>(&error),
                                            &error_length) == 0);

        result = has_status &&
                 error      == 0;
    }

    return result;
}

bool PCStats::Protocol::TcpConnection::would_block()
{
#ifdef _WIN32
    const int error = WSAGetLastError();

    return error == WSAEINPROGRESS ||
           error == WSAEWOULDBLOCK;
#else
    return errno == EAGAIN      ||
           errno == EINPROGRESS ||
           errno == EWOULDBLOCK;
#endif
}
