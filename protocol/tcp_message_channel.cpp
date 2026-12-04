#include "tcp_message_channel.h"

PCStats::Protocol::TcpMessageChannel::TcpMessageChannel(TcpConnection& in_connection)
    :m_connection(in_connection)
{
}

bool PCStats::Protocol::TcpMessageChannel::has_queued_bytes() const
{
    return (m_queue_vec.empty() == false);
}

void PCStats::Protocol::TcpMessageChannel::queue_frame(const ByteVec& in_frame)
{
    m_queue_vec.insert(m_queue_vec.end(),
                       in_frame.begin (),
                       in_frame.end   () );
}

bool PCStats::Protocol::TcpMessageChannel::receive_messages(MessageVec* out_message_vec_ptr)
{
    constexpr uint32_t N_CHUNK_BYTES = 1024;
    // So that a sender which never pauses cannot hold the caller.
    constexpr uint32_t N_MAX_CHUNKS = 16;

    uint32_t n_chunks   = 0;
    uint32_t n_received = 0;
    bool     result     = true;

    out_message_vec_ptr->clear();

    do
    {
        uint8_t chunk_u8vec1024[N_CHUNK_BYTES];

        result = m_connection.receive_bytes(chunk_u8vec1024,
                                            N_CHUNK_BYTES,
                                            &n_received);

        if (n_received > 0)
        {
            Message     message;
            DecodeState state = DecodeState::NEEDS_MORE;

            m_decoder.add_bytes(chunk_u8vec1024,
                                n_received);

            state = m_decoder.decode_next(&message);

            while (state == DecodeState::MESSAGE)
            {
                out_message_vec_ptr->push_back(message);

                state = m_decoder.decode_next(&message);
            }

            if (state != DecodeState::NEEDS_MORE)
            {
                result = false;
            }
        }

        n_chunks++;
    }
    while (result                     &&
           n_received >  0            &&
           n_chunks   <  N_MAX_CHUNKS);

    return result;
}

bool PCStats::Protocol::TcpMessageChannel::send_queued(uint32_t* out_n_sent_ptr)
{
    bool result = m_connection.is_open();

    *out_n_sent_ptr = 0;

    if (m_queue_vec.empty() == false)
    {
        const uint32_t n_queued = static_cast<uint32_t>(m_queue_vec.size() );

        result = m_connection.send_bytes(m_queue_vec.data(),
                                         n_queued,
                                         out_n_sent_ptr);

        m_queue_vec.erase(m_queue_vec.begin(),
                          m_queue_vec.begin() + *out_n_sent_ptr);
    }

    return result;
}
