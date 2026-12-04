#include <gtest/gtest.h>

#include <winsock2.h>
#include <ws2tcpip.h>

#include <chrono>
#include <thread>

#include "protocol/message_decoder.h"
#include "protocol/message_encoder.h"
#include "protocol/tcp_connection.h"

namespace Protocol = PCStats::Protocol;

namespace
{
    // Two connections joined over the loopback adapter.
    struct LinkFixture
    {
        LinkFixture()
        {
            sockaddr_in address = {};
            int         length  = sizeof(address);
            const SOCKET listener = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

            address.sin_family      = AF_INET;
            address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

            bind       (listener, reinterpret_cast<sockaddr*>(&address), length);
            listen     (listener, 1);
            getsockname(listener, reinterpret_cast<sockaddr*>(&address), &length);

            port      = ntohs(address.sin_port);
            is_joined = near_side.open("127.0.0.1", port, 2000);

            if (is_joined)
            {
                far_side.attach(static_cast<intptr_t>(accept(listener, nullptr, nullptr) ) );
            }

            closesocket(listener);
        }

        // Created first: it is what makes sockets available.
        Protocol::TcpConnection far_side;
        bool                    is_joined = false;
        Protocol::TcpConnection near_side;
        uint16_t                port      = 0;
    };

    void pause()
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(20) );
    }
}

TEST(TcpConnection, CarriesAMessage)
{
    LinkFixture              link;
    Protocol::ByteVec        frame;
    Protocol::MessageDecoder decoder;
    Protocol::Message        message;
    Protocol::DecodeState    state     = Protocol::DecodeState::NEEDS_MORE;
    uint32_t                 n_sent    = 0;
    uint8_t                  buffer[7];

    ASSERT_TRUE(link.is_joined);
    ASSERT_TRUE(link.far_side.is_open() );
    ASSERT_TRUE(Protocol::MessageEncoder::encode_sample({1, {}, 2, {3.0f, 4.0f}}, &frame) );
    ASSERT_TRUE(link.near_side.send_bytes(frame.data(), static_cast<uint32_t>(frame.size() ), &n_sent) );
    ASSERT_EQ  (n_sent, frame.size() );

    for (uint32_t n_try = 0; n_try < 100 && state == Protocol::DecodeState::NEEDS_MORE; n_try++)
    {
        uint32_t n_received = 0;

        ASSERT_TRUE(link.far_side.receive_bytes(buffer, sizeof(buffer), &n_received) );

        decoder.add_bytes(buffer, n_received);

        state = decoder.decode_next(&message);

        if (n_received == 0)
        {
            pause();
        }
    }

    ASSERT_EQ(state,                       Protocol::DecodeState::MESSAGE);
    EXPECT_EQ(message.sample.value_vec[1], 4.0f);
}

TEST(TcpConnection, DoesNotWaitWhenNothingArrived)
{
    LinkFixture link;
    uint8_t     buffer[8];
    uint32_t    n_received = 99;

    EXPECT_TRUE(link.far_side.receive_bytes(buffer, sizeof(buffer), &n_received) );
    EXPECT_EQ  (n_received, 0u);
}

TEST(TcpConnection, NoticesTheOtherSideClosing)
{
    LinkFixture link;
    uint8_t     buffer[8];
    uint32_t    n_received = 0;

    link.near_side.close_connection();
    pause();

    EXPECT_FALSE(link.far_side.receive_bytes(buffer, sizeof(buffer), &n_received) );
    EXPECT_FALSE(link.far_side.is_open() );
}

TEST(TcpConnection, RefusesRatherThanWaitsWhenNobodyReads)
{
    LinkFixture             link;
    const Protocol::ByteVec block(1024, 0);
    uint32_t                n_refusals = 0;

    link.near_side.set_send_buffer_size(8192);

    const auto start = std::chrono::steady_clock::now();

    for (uint32_t n_block = 0; n_block < 4096 && n_refusals == 0; n_block++)
    {
        uint32_t n_sent = 0;

        ASSERT_TRUE(link.near_side.send_bytes(block.data(), static_cast<uint32_t>(block.size() ), &n_sent) );

        if (n_sent == 0)
        {
            n_refusals++;
        }
    }

    EXPECT_GT(n_refusals,                                                      0u);
    EXPECT_LT(std::chrono::steady_clock::now() - start, std::chrono::seconds(2) );
}

TEST(TcpConnection, FailsToOpenWhereNobodyListens)
{
    uint16_t port = 0;

    {
        // The port of a listener that is gone again.
        LinkFixture link;

        port = link.port;
    }

    Protocol::TcpConnection connection;

    EXPECT_FALSE(connection.open("127.0.0.1", port, 3000) );
    EXPECT_FALSE(connection.open("not an address", port, 100) );
    EXPECT_FALSE(connection.is_open() );
}
