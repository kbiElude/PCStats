#include "utils.h"

#include "native_socket.h"

void PCStats::Protocol::Utils::close_socket(const intptr_t in_socket)
{
#ifdef _WIN32
    ::closesocket(static_cast<NativeSocket>(in_socket) );
#else
    close(static_cast<NativeSocket>(in_socket) );
#endif
}

uint16_t PCStats::Protocol::Utils::get_bound_port(const intptr_t in_socket)
{
    sockaddr_in   address = {};
    AddressLength length  = sizeof(address);
    uint16_t      result  = 0;

    const bool is_known = (::getsockname(static_cast<NativeSocket>(in_socket),
                                         reinterpret_cast<sockaddr*>(&address),
                                         &length) == 0);

    if (is_known)
    {
        result = ::ntohs(address.sin_port);
    }

    return result;
}

intptr_t PCStats::Protocol::Utils::open_bound_socket(const int          in_type,
                                                     const std::string& in_ip_address,
                                                     const uint16_t     in_port)
{
    sockaddr_in address  = {};
    bool        is_ready = false;
    intptr_t    result   = NO_SOCKET;

    address.sin_family = AF_INET;
    address.sin_port   = ::htons(in_port);

    const bool is_address_valid = (::inet_pton(AF_INET,
                                               in_ip_address.c_str(),
                                               &address.sin_addr) == 1);

    if (is_address_valid)
    {
        result = static_cast<intptr_t>(::socket(AF_INET,
                                                in_type,
                                                0) );
    }

    if (result != NO_SOCKET)
    {
#ifndef _WIN32
        // Lets a closed port be taken again at once; on Windows the option would let others take it too.
        const int is_enabled = 1;

        ::setsockopt(static_cast<NativeSocket>(result),
                     SOL_SOCKET,
                     SO_REUSEADDR,
                     &is_enabled,
                     sizeof(is_enabled) );
#endif

        const bool is_bound = (::bind(static_cast<NativeSocket>(result),
                                      reinterpret_cast<const sockaddr*>(&address),
                                      sizeof(address) ) == 0);

        if (is_bound)
        {
            is_ready = set_non_blocking(result);
        }

        if (is_ready == false)
        {
            close_socket(result);

            result = NO_SOCKET;
        }
    }

    return result;
}

bool PCStats::Protocol::Utils::set_non_blocking(const intptr_t in_socket)
{
    bool result = false;

#ifdef _WIN32
    u_long is_enabled = 1;

    result = (::ioctlsocket(static_cast<NativeSocket>(in_socket),
                            FIONBIO,
                            &is_enabled) == 0);
#else
    const NativeSocket native_socket = static_cast<NativeSocket>(in_socket);
    const int          flags         = fcntl(native_socket,
                                             F_GETFL,
                                             0);

    result = (fcntl(native_socket,
                    F_SETFL,
                    flags | O_NONBLOCK) == 0);
#endif

    return result;
}

void PCStats::Protocol::Utils::start_sockets()
{
#ifdef _WIN32
    // Counted by Windows, so everyone may ask.
    WSADATA data;

    ::WSAStartup(MAKEWORD(2, 2),
                 &data);
#endif
}

void PCStats::Protocol::Utils::stop_sockets()
{
#ifdef _WIN32
    ::WSACleanup();
#endif
}

bool PCStats::Protocol::Utils::would_block()
{
    bool result = false;

#ifdef _WIN32
    const int error = ::WSAGetLastError();

    result = error == WSAEINPROGRESS ||
             error == WSAEWOULDBLOCK;
#else
    result = errno == EAGAIN      ||
             errno == EINPROGRESS ||
             errno == EWOULDBLOCK;
#endif

    return result;
}
