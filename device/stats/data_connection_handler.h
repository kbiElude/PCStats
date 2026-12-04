#pragma once

#include <atomic>
#include <thread>

#include "i_data_connection.h"
#include "types.h"

namespace PCStats::Device::Stats
{
    // Handles one connection: ticks it in a thread of its own, between start() and stop().
    class DataConnectionHandler
    {
    public:
        DataConnectionHandler(IDataConnection& in_connection,
                             const ClockFunc& in_clock_func);
        ~DataConnectionHandler();

        // Does nothing if already running.
        void start();
        // Waits for the thread to end; does nothing if not running.
        void stop();

    private:
        void run();

        static void configure_next_thread();

        const ClockFunc   m_clock_func;
        IDataConnection&  m_connection;
        std::atomic<bool> m_is_stopping{false};
        std::thread       m_thread;
    };
}
