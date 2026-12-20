#include "host_tcp_listener.h"

#include "../../protocol/native_socket.h"

PCStats::Device::Hosts::HostTcpListener::HostTcpListener()
{
    Protocol::Utils::start_sockets();
}

PCStats::Device::Hosts::HostTcpListener::~HostTcpListener()
{
    close_listener                ();
    Protocol::Utils::stop_sockets();
}

void PCStats::Device::Hosts::HostTcpListener::close_listener()
{
    if (m_socket != Protocol::Utils::NO_SOCKET)
    {
        Protocol::Utils::close_socket(m_socket);

        m_socket = Protocol::Utils::NO_SOCKET;
    }
}

uint16_t PCStats::Device::Hosts::HostTcpListener::get_port() const
{
    uint16_t result = 0;

    if (m_socket != Protocol::Utils::NO_SOCKET)
    {
        result = Protocol::Utils::get_bound_port(m_socket);
    }

    return result;
}

bool PCStats::Device::Hosts::HostTcpListener::is_open() const
{
    return (m_socket != Protocol::Utils::NO_SOCKET);
}

bool PCStats::Device::Hosts::HostTcpListener::open(const std::string& in_ip_address,
                                                   const uint16_t     in_port)
{
    constexpr int N_MAX_WAITING = 4;

    close_listener();

    m_socket = Protocol::Utils::open_bound_socket(SOCK_STREAM,
                                                  in_ip_address,
                                                  in_port);

    if (m_socket != Protocol::Utils::NO_SOCKET)
    {
        const bool is_listening = (::listen(static_cast<Protocol::NativeSocket>(m_socket),
                                            N_MAX_WAITING) == 0);

        if (is_listening == false)
        {
            close_listener();
        }
    }

    return is_open();
}

bool PCStats::Device::Hosts::HostTcpListener::poll_connection(intptr_t* out_socket_ptr)
{
    bool result = false;

    if (m_socket != Protocol::Utils::NO_SOCKET)
    {
        const intptr_t accepted_socket = static_cast<intptr_t>(::accept(static_cast<Protocol::NativeSocket>(m_socket),
                                                                        nullptr,
                                                                        nullptr) );

        if (accepted_socket != Protocol::Utils::NO_SOCKET)
        {
            *out_socket_ptr = accepted_socket;
            result          = true;
        }
    }

    return result;
}
