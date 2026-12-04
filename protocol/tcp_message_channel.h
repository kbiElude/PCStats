#pragma once

#include "message_decoder.h"
#include "tcp_connection.h"
#include "types.h"

namespace PCStats::Protocol
{
    // Messages over a connection: queues outgoing frames until there is room and turns incoming bytes into messages.
    // Belongs to one open connection; neither waits. For one thread at a time.
    class TcpMessageChannel
    {
    public:
        explicit TcpMessageChannel(TcpConnection& in_connection);

        bool has_queued_bytes() const;
        void queue_frame     (const ByteVec& in_frame);
        // Replaces the output with what has arrived. False once the link is gone or the other side broke the protocol;
        // the messages that came before are still handed out.
        bool receive_messages(MessageVec* out_message_vec_ptr);
        // Hands over as much of the queue as there is room for; false once the link is gone.
        bool send_queued(uint32_t* out_n_sent_ptr);

    private:
        TcpConnection& m_connection;
        MessageDecoder m_decoder;
        ByteVec        m_queue_vec;
    };
}
