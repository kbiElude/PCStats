#pragma once

#include <chrono>
#include <cstdint>
#include <memory>
#include <string>

#include "../../protocol/tcp_connection.h"
#include "../../protocol/tcp_message_channel.h"
#include "../../protocol/types.h"
#include "types.h"

namespace PCStats::Win64::Agent
{
    // The exchange with the board over one link: announces this PC, sends samples and learns the rate wanted. For one
    // thread.
    class BoardTcpConnection
    {
    public:
        // Queues the description unless it is the one sent last.
        void announce(const Protocol::HostDescriptor& in_descriptor);
        // Sends what is queued and takes in what has arrived; false once the link is lost. Does not wait.
        bool exchange();
        // Why exchange() or open() returned false.
        const std::string& get_error() const;
        // Zero until the board has said.
        uint32_t get_sample_rate() const;
        // For one use only: a new link takes a new object.
        bool open(const BoardAddress& in_address,
                  const uint32_t      in_time_limit_ms);
        // False if left out because the link has not yet taken what was queued before.
        bool send_samples(const StatSampleVec& in_sample_vec);

    private:
        typedef std::chrono::steady_clock::time_point TimePoint;

        Protocol::TcpConnection                      m_connection;
        std::unique_ptr<Protocol::TcpMessageChannel> m_channel_ptr;
        std::string                                  m_error;
        Protocol::ByteVec                            m_last_announcement_vec;
        // The last time the link took something, or had nothing to take.
        TimePoint                                    m_last_progress;
        uint32_t                                     m_sample_rate_hz = 0;
    };
}
