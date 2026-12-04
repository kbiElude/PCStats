#pragma once

#include <atomic>
#include <cstdint>
#include <thread>

#include "../../protocol/tcp_connection.h"
#include "../../protocol/tcp_message_channel.h"
#include "../stats/host_data_manager.h"
#include "../stats/types.h"

namespace PCStats::Device::Hosts
{
    // One connected PC, handled in a thread of its own: passes what the PC sends on to the host data and tells it the
    // sample rate. A PC that closes the link, breaks the protocol or stays silent for long finishes the connection.
    class HostTcpConnection
    {
    public:
        static constexpr uint32_t SILENCE_LIMIT_MS = 10000;

        // Takes over the socket of a PC just accepted.
        HostTcpConnection(const intptr_t          in_socket,
                          Stats::HostDataManager& in_data_manager,
                          const Stats::ClockFunc& in_clock_func,
                          const uint32_t          in_sample_rate_hz);
        ~HostTcpConnection();

        // Zero until the PC has announced itself.
        uint32_t get_host_id    () const;
        bool     is_finished    () const;
        void     set_sample_rate(const uint32_t in_rate_hz);

    private:
        bool handle_message(const Protocol::Message& in_message);
        void run           ();

        static void configure_next_thread();

        Protocol::TcpConnection     m_connection;
        Protocol::TcpMessageChannel m_channel;
        const Stats::ClockFunc      m_clock_func;
        Stats::HostDataManager&     m_data_manager;
        // The atomics are all that other threads touch.
        std::atomic<uint32_t>       m_host_id{0};
        std::atomic<bool>           m_is_finished{false};
        std::atomic<bool>           m_is_stopping{false};
        std::thread                 m_thread;
        std::atomic<uint32_t>       m_wanted_rate_hz;
    };
}
