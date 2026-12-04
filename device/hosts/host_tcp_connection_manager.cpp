#include "host_tcp_connection_manager.h"

#include <set>

#include "../../protocol/utils.h"

PCStats::Device::Hosts::HostTcpConnectionManager::HostTcpConnectionManager(Stats::HostDataManager& in_data_manager,
                                                                           const Stats::ClockFunc& in_clock_func)
    :m_clock_func  (in_clock_func),
     m_data_manager(in_data_manager)
{
}

PCStats::Device::Hosts::HostTcpConnectionManager::~HostTcpConnectionManager()
{
    stop();
}

void PCStats::Device::Hosts::HostTcpConnectionManager::accept_connections()
{
    intptr_t new_socket = Protocol::Utils::NO_SOCKET;
    bool     has_socket = m_listener.poll_connection(&new_socket);

    while (has_socket)
    {
        if (m_connection_ptr_vec.size() < N_MAX_CONNECTIONS)
        {
            std::unique_ptr<HostTcpConnection> connection_ptr(new HostTcpConnection(new_socket,
                                                                                    m_data_manager,
                                                                                    m_clock_func,
                                                                                    m_sample_rate_hz) );

            m_connection_ptr_vec.push_back(std::move(connection_ptr) );
        }
        else
        {
            Protocol::Utils::close_socket(new_socket);
        }

        has_socket = m_listener.poll_connection(&new_socket);
    }
}

void PCStats::Device::Hosts::HostTcpConnectionManager::drop_connections()
{
    std::set<uint32_t> linked_host_id_set;
    std::set<uint32_t> lost_host_id_set;

    // Newest first, so that a PC which has connected again keeps the new link.
    for (size_t n_connection = m_connection_ptr_vec.size(); n_connection > 0; n_connection--)
    {
        const HostTcpConnection& connection = *m_connection_ptr_vec[n_connection - 1];

        // In this order: the id of a finished connection no longer changes.
        const bool     is_finished = connection.is_finished();
        const uint32_t host_id     = connection.get_host_id();

        const bool is_replaced = host_id                           != 0 &&
                                 linked_host_id_set.count(host_id) != 0;

        if (is_finished ||
            is_replaced)
        {
            if (host_id != 0)
            {
                lost_host_id_set.insert(host_id);
            }

            m_connection_ptr_vec.erase(m_connection_ptr_vec.begin() + (n_connection - 1) );
        }
        else
        if (host_id != 0)
        {
            linked_host_id_set.insert(host_id);
        }
    }

    for (const uint32_t host_id : lost_host_id_set)
    {
        const bool is_still_linked = (linked_host_id_set.count(host_id) != 0);

        if (is_still_linked == false)
        {
            m_data_manager.mark_host_stale(host_id);
        }
    }
}

uint16_t PCStats::Device::Hosts::HostTcpConnectionManager::get_discovery_port() const
{
    return m_discovery_handler.get_port();
}

uint16_t PCStats::Device::Hosts::HostTcpConnectionManager::get_tcp_port() const
{
    return m_listener.get_port();
}

void PCStats::Device::Hosts::HostTcpConnectionManager::open_sockets()
{
    const bool is_listening = m_listener.is_open();

    if (is_listening == false)
    {
        m_listener.open(m_settings.bind_ip_address,
                        m_settings.tcp_port);
    }

    const bool is_answering = m_discovery_handler.is_open();

    if (is_answering == false)
    {
        m_discovery_handler.open(m_settings.bind_ip_address,
                                 m_settings.discovery_port);
    }
}

void PCStats::Device::Hosts::HostTcpConnectionManager::set_sample_rate(const uint32_t in_rate_hz)
{
    m_sample_rate_hz = in_rate_hz;

    for (const std::unique_ptr<HostTcpConnection>& connection_ptr : m_connection_ptr_vec)
    {
        connection_ptr->set_sample_rate(in_rate_hz);
    }
}

void PCStats::Device::Hosts::HostTcpConnectionManager::start(const HostNetworkSettings& in_settings)
{
    if (m_is_running == false)
    {
        m_is_running = true;
        m_settings   = in_settings;

        open_sockets();
    }
}

void PCStats::Device::Hosts::HostTcpConnectionManager::stop()
{
    std::set<uint32_t> host_id_set;

    for (const std::unique_ptr<HostTcpConnection>& connection_ptr : m_connection_ptr_vec)
    {
        const uint32_t host_id = connection_ptr->get_host_id();

        host_id_set.insert(host_id);
    }

    // The threads have ended before their PCs are marked, so nothing revives them.
    m_connection_ptr_vec.clear       ();
    m_discovery_handler.close_handler();
    m_listener.close_listener        ();

    for (const uint32_t host_id : host_id_set)
    {
        m_data_manager.mark_host_stale(host_id);
    }

    m_is_running = false;
}

void PCStats::Device::Hosts::HostTcpConnectionManager::tick()
{
    if (m_is_running)
    {
        // Again, in case one could not be opened before.
        open_sockets();

        const bool is_listening = m_listener.is_open();

        if (is_listening)
        {
            const uint16_t tcp_port = m_listener.get_port();

            m_discovery_handler.answer_queries(tcp_port);
        }

        accept_connections();
        drop_connections  ();
    }
}
