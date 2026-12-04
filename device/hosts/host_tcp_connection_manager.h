#pragma once

#include <cstdint>
#include <memory>
#include <vector>

#include "../stats/host_data_manager.h"
#include "../stats/types.h"
#include "host_tcp_connection.h"
#include "host_tcp_listener.h"
#include "host_udp_discovery_handler.h"
#include "types.h"

namespace PCStats::Device::Hosts
{
    // The connections to PCs: answers their searches, accepts them and drops those that have ended, which shows their
    // PCs as disconnected. For one thread.
    class HostTcpConnectionManager
    {
    public:
        static constexpr uint32_t N_MAX_CONNECTIONS = 4;

        HostTcpConnectionManager(Stats::HostDataManager& in_data_manager,
                                 const Stats::ClockFunc& in_clock_func);
        ~HostTcpConnectionManager();

        // Zero while not listening.
        uint16_t get_discovery_port() const;
        uint16_t get_tcp_port      () const;
        void     set_sample_rate   (const uint32_t in_rate_hz);
        // Does nothing if already running.
        void start(const HostNetworkSettings& in_settings);
        // Ends every connection.
        void stop();
        // Does what has come up since the last call; does not wait.
        void tick();

    private:
        void accept_connections();
        void drop_connections  ();
        void open_sockets      ();

        const Stats::ClockFunc                          m_clock_func;
        std::vector<std::unique_ptr<HostTcpConnection>> m_connection_ptr_vec;
        Stats::HostDataManager&                         m_data_manager;
        HostUdpDiscoveryHandler                         m_discovery_handler;
        bool                                            m_is_running     = false;
        HostTcpListener                                 m_listener;
        uint32_t                                        m_sample_rate_hz = 30;
        HostNetworkSettings                             m_settings;
    };
}
