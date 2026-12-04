#pragma once

#include <atomic>
#include <cstdint>
#include <mutex>
#include <string>
#include <thread>

#include "board_tcp_connection.h"
#include "board_udp_discovery_handler.h"
#include "host_stats_collector.h"
#include "types.h"

namespace PCStats::Win64::Agent
{
    // Keeps this PC reporting to the board, in a thread of its own: finds the board, connects, sends at the rate asked
    // for and starts over whenever the link is lost.
    class BoardTcpConnectionManager
    {
    public:
        explicit BoardTcpConnectionManager(const AgentSettings& in_settings);
        ~BoardTcpConnectionManager();

        // Safe to call from any thread.
        AgentStatus get_status() const;
        // Does nothing if already running.
        void start();
        // Waits for the thread to end; does nothing if not running.
        void stop();

    private:
        // Guarded by the mutex.
        struct State
        {
            mutable std::mutex mutex;
            AgentStatus        status;
        };

        void run        ();
        void serve      (BoardTcpConnection* inout_connection_ptr);
        void set_error  (const std::string&  in_error);
        void set_state  (const AgentState    in_state);
        bool try_to_find(BoardAddress*       out_address_ptr);
        void wait       (const uint32_t      in_duration_ms) const;

        HostStatsCollector       m_collector;
        BoardUdpDiscoveryHandler m_discovery_handler;
        std::atomic<bool>        m_is_stopping{false};
        const AgentSettings      m_settings;
        State                    m_state;
        std::thread              m_thread;
    };
}
