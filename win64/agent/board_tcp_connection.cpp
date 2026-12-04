#include "board_tcp_connection.h"

#include "../../protocol/message_encoder.h"

void PCStats::Win64::Agent::BoardTcpConnection::announce(const Protocol::HostDescriptor& in_descriptor)
{
    Protocol::ByteVec frame;

    const bool is_encoded = Protocol::MessageEncoder::encode_announce(in_descriptor,
                                                                      &frame);

    if (is_encoded                              &&
        frame         != m_last_announcement_vec &&
        m_channel_ptr != nullptr)
    {
        m_channel_ptr->queue_frame(frame);

        m_last_announcement_vec = frame;
    }
}

bool PCStats::Win64::Agent::BoardTcpConnection::exchange()
{
    // Longer than any hiccup of a link that is still there.
    constexpr std::chrono::seconds STALL_LIMIT(5);

    bool result = (m_channel_ptr != nullptr);

    if (result)
    {
        Protocol::MessageVec message_vec;
        uint32_t             n_sent      = 0;

        result = m_channel_ptr->receive_messages(&message_vec);

        for (const Protocol::Message& message : message_vec)
        {
            if (message.type == Protocol::MessageType::SET_SAMPLE_RATE)
            {
                m_sample_rate_hz = message.sample_rate_hz;
            }
        }

        if (result)
        {
            result = m_channel_ptr->send_queued(&n_sent);
        }

        if (result == false)
        {
            m_error = "the connection to the board was lost";
        }
        else
        {
            const TimePoint now        = std::chrono::steady_clock::now();
            const bool      has_queued = m_channel_ptr->has_queued_bytes();

            if (n_sent     > 0     ||
                has_queued == false)
            {
                m_last_progress = now;
            }

            if (now - m_last_progress >= STALL_LIMIT)
            {
                m_error = "the board stopped taking data";
                result  = false;
            }
        }

        if (result == false)
        {
            m_connection.close_connection();
        }
    }

    return result;
}

const std::string& PCStats::Win64::Agent::BoardTcpConnection::get_error() const
{
    return m_error;
}

uint32_t PCStats::Win64::Agent::BoardTcpConnection::get_sample_rate() const
{
    return m_sample_rate_hz;
}

bool PCStats::Win64::Agent::BoardTcpConnection::open(const BoardAddress& in_address,
                                                     const uint32_t      in_time_limit_ms)
{
    // Small, so that readings do not pile up behind a slow link.
    constexpr uint32_t N_SEND_BUFFER_BYTES = 8192;

    const bool result = m_connection.open(in_address.ip_address,
                                          in_address.tcp_port,
                                          in_time_limit_ms);

    if (result)
    {
        m_connection.set_send_buffer_size(N_SEND_BUFFER_BYTES);
        m_channel_ptr.reset              (new Protocol::TcpMessageChannel(m_connection) );

        m_last_progress = std::chrono::steady_clock::now();
    }
    else
    {
        m_error = "cannot connect to the board";
    }

    return result;
}

bool PCStats::Win64::Agent::BoardTcpConnection::send_samples(const StatSampleVec& in_sample_vec)
{
    bool result = false;

    if (m_channel_ptr != nullptr)
    {
        const bool has_queued = m_channel_ptr->has_queued_bytes();

        if (has_queued == false)
        {
            for (const Protocol::StatSample& sample : in_sample_vec)
            {
                Protocol::ByteVec frame;

                const bool is_encoded = Protocol::MessageEncoder::encode_sample(sample,
                                                                                &frame);

                if (is_encoded)
                {
                    m_channel_ptr->queue_frame(frame);
                }
            }

            result = true;
        }
    }

    return result;
}
