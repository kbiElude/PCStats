#include "board_tcp_connection_manager.h"

#include <algorithm>
#include <chrono>
#include <windows.h>

// Needs windows.h before it.
#include <timeapi.h>

PCStats::Win64::Agent::BoardTcpConnectionManager::BoardTcpConnectionManager(const AgentSettings& in_settings)
    :m_collector(in_settings.is_process_list_enabled),
     m_settings (in_settings)
{
}

PCStats::Win64::Agent::BoardTcpConnectionManager::~BoardTcpConnectionManager()
{
    stop();
}

PCStats::Win64::Agent::AgentStatus PCStats::Win64::Agent::BoardTcpConnectionManager::get_status() const
{
    AgentStatus result;

    {
        std::lock_guard<std::mutex> lock(m_state.mutex);

        result = m_state.status;
    }

    return result;
}

void PCStats::Win64::Agent::BoardTcpConnectionManager::run()
{
    constexpr uint32_t CONNECT_TIME_LIMIT_MS = 1000;
    constexpr uint32_t RETRY_PAUSE_MS        = 500;
    constexpr UINT     TIMER_RESOLUTION_MS   = 1;

    // Without it the pauses between samples last up to 16 ms longer than asked.
    ::timeBeginPeriod(TIMER_RESOLUTION_MS);

    while (m_is_stopping == false)
    {
        BoardAddress address;

        const bool is_found = try_to_find(&address);

        if (is_found)
        {
            BoardTcpConnection connection;

            {
                std::lock_guard<std::mutex> lock(m_state.mutex);

                m_state.status.board_ip_address = address.ip_address;
                m_state.status.state            = AgentState::CONNECTING;
            }

            const bool is_open = connection.open(address,
                                                 CONNECT_TIME_LIMIT_MS);

            if (is_open)
            {
                serve(&connection);
            }
            else
            {
                set_error(connection.get_error() );
            }
        }

        wait(RETRY_PAUSE_MS);
    }

    ::timeEndPeriod(TIMER_RESOLUTION_MS);
    set_state      (AgentState::STOPPED);
}

void PCStats::Win64::Agent::BoardTcpConnectionManager::serve(BoardTcpConnection* inout_connection_ptr)
{
    constexpr std::chrono::seconds      DESCRIPTION_INTERVAL(1);
    constexpr std::chrono::milliseconds MAX_PAUSE           (5);
    constexpr uint32_t                  US_PER_S             = 1000000;

    Protocol::HostDescriptor descriptor;
    bool                     is_linked  = true;
    StatSampleVec            sample_vec;

    auto next_description = std::chrono::steady_clock::now();
    auto next_sample      = next_description;

    {
        std::lock_guard<std::mutex> lock(m_state.mutex);

        m_state.status.last_error.clear();

        m_state.status.n_batches_sent    = 0;
        m_state.status.n_batches_skipped = 0;
        m_state.status.sample_rate_hz    = 0;
        m_state.status.state             = AgentState::CONNECTED;
    }

    while (m_is_stopping == false &&
           is_linked)
    {
        const auto now = std::chrono::steady_clock::now();

        // Limits change now and then; the connection leaves out what has not.
        if (now >= next_description)
        {
            m_collector.describe          (&descriptor);
            inout_connection_ptr->announce(descriptor);

            next_description = now + DESCRIPTION_INTERVAL;
        }

        const uint32_t rate_hz = inout_connection_ptr->get_sample_rate();

        if (rate_hz >  0           &&
            now     >= next_sample)
        {
            const std::chrono::microseconds interval(US_PER_S / rate_hz);

            m_collector.collect(&sample_vec);

            const bool is_sent = inout_connection_ptr->send_samples(sample_vec);

            {
                std::lock_guard<std::mutex> lock(m_state.mutex);

                m_state.status.n_batches_sent    += is_sent ? 1 : 0;
                m_state.status.n_batches_skipped += is_sent ? 0 : 1;
                m_state.status.sample_rate_hz     = rate_hz;
            }

            next_sample += interval;

            // A late batch is not made up for.
            if (next_sample < now)
            {
                next_sample = now + interval;
            }
        }

        is_linked = inout_connection_ptr->exchange();

        if (is_linked)
        {
            const auto latest_wake = now + MAX_PAUSE;
            const auto wake        = (rate_hz > 0) ? std::min<std::chrono::steady_clock::time_point>(next_sample, latest_wake)
                                                   : latest_wake;

            std::this_thread::sleep_until(wake);
        }
        else
        {
            set_error(inout_connection_ptr->get_error() );
        }
    }
}

void PCStats::Win64::Agent::BoardTcpConnectionManager::set_error(const std::string& in_error)
{
    {
        std::lock_guard<std::mutex> lock(m_state.mutex);

        m_state.status.last_error = in_error;
        m_state.status.state      = AgentState::SEARCHING;
    }
}

void PCStats::Win64::Agent::BoardTcpConnectionManager::set_state(const AgentState in_state)
{
    {
        std::lock_guard<std::mutex> lock(m_state.mutex);

        m_state.status.state = in_state;
    }
}

void PCStats::Win64::Agent::BoardTcpConnectionManager::start()
{
    if (m_thread.joinable() == false)
    {
        m_is_stopping = false;

        set_state(AgentState::SEARCHING);

        m_thread = std::thread(&BoardTcpConnectionManager::run,
                               this);
    }
}

void PCStats::Win64::Agent::BoardTcpConnectionManager::stop()
{
    if (m_thread.joinable() )
    {
        m_is_stopping = true;

        m_thread.join();
    }
}

bool PCStats::Win64::Agent::BoardTcpConnectionManager::try_to_find(BoardAddress* out_address_ptr)
{
    constexpr uint32_t SEARCH_TIME_LIMIT_MS = 1000;

    bool result = true;

    if (m_settings.board_ip_address.empty() )
    {
        result = m_discovery_handler.find_board(m_settings,
                                                SEARCH_TIME_LIMIT_MS,
                                                out_address_ptr);

        if (result == false)
        {
            set_error("no board has answered");
        }
    }
    else
    {
        out_address_ptr->ip_address = m_settings.board_ip_address;
        out_address_ptr->tcp_port   = m_settings.board_tcp_port;
    }

    return result;
}

void PCStats::Win64::Agent::BoardTcpConnectionManager::wait(const uint32_t in_duration_ms) const
{
    constexpr std::chrono::milliseconds SLICE(10);

    const auto end = std::chrono::steady_clock::now() + std::chrono::milliseconds(in_duration_ms);

    while (m_is_stopping                    == false &&
           std::chrono::steady_clock::now() <  end)
    {
        std::this_thread::sleep_for(SLICE);
    }
}
