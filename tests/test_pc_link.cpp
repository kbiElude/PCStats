// The board's host classes and the PC agent talking to each other over the loopback adapter.
#include <gtest/gtest.h>

#include <winsock2.h>
#include <windows.h>

#include <atomic>
#include <chrono>
#include <functional>
#include <thread>

#include "hosts/host_tcp_connection_manager.h"
#include "protocol/message_encoder.h"
#include "protocol/tcp_connection.h"
#include "win64/agent/board_tcp_connection_manager.h"
#include "win64/agent/utils.h"

namespace Agent    = PCStats::Win64::Agent;
namespace Hosts    = PCStats::Device::Hosts;
namespace Protocol = PCStats::Protocol;
namespace Stats    = PCStats::Device::Stats;

namespace
{
    constexpr uint32_t STAT_CPU_CORES = static_cast<uint32_t>(Agent::StatId::CPU_CORES);

    uint32_t get_steady_ms()
    {
        return static_cast<uint32_t>(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch() ).count() );
    }

    struct BoardFixture
    {
        BoardFixture()
            :data_manager      ([this] { return get_steady_ms() + skipped_ms.load(); },
                                220),
             connection_manager(data_manager,
                                [this] { return get_steady_ms() + skipped_ms.load(); })
        {
            connection_manager.start({"127.0.0.1", 0, 0});
        }

        Agent::AgentSettings make_direct_settings() const
        {
            return {"127.0.0.1", connection_manager.get_tcp_port(), "", 0};
        }

        // Plays the board's main loop until the condition holds or two seconds have passed.
        bool run_until(const std::function<bool()>& in_condition_func)
        {
            const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(2);
            bool       result   = false;

            while (result == false && std::chrono::steady_clock::now() < deadline)
            {
                connection_manager.tick();
                data_manager.refresh   ();

                result = in_condition_func();

                std::this_thread::sleep_for(std::chrono::milliseconds(5) );
            }

            return result;
        }

        bool has_host(const bool in_is_stale)
        {
            const Stats::HostRecordVec host_vec = data_manager.get_hosts();

            return host_vec.size() == 1 && host_vec[0].is_stale == in_is_stale;
        }

        std::atomic<uint32_t>           skipped_ms{0};
        Stats::HostDataManager          data_manager;
        Hosts::HostTcpConnectionManager connection_manager;
    };

    // A PC reduced to a socket.
    bool announce_over(Protocol::TcpConnection& in_connection,
                       const uint16_t           in_port)
    {
        Protocol::ByteVec frame;
        uint32_t          n_sent = 0;
        bool              result = in_connection.open("127.0.0.1", in_port, 1000);

        Protocol::MessageEncoder::encode_announce({42, "RAW", {}}, &frame);

        if (result)
        {
            result = in_connection.send_bytes(frame.data(), static_cast<uint32_t>(frame.size() ), &n_sent);
        }

        return result;
    }

    bool is_closed(Protocol::TcpConnection& in_connection)
    {
        uint8_t  buffer[64];
        uint32_t n_received = 0;

        return in_connection.receive_bytes(buffer, sizeof(buffer), &n_received) == false;
    }
}

TEST(PcLink, CarriesThisPcToTheBoard)
{
    BoardFixture                     board;
    Agent::BoardTcpConnectionManager agent(board.make_direct_settings() );
    Protocol::StatSample             sample;

    agent.start();

    ASSERT_TRUE(board.run_until([&] { return board.data_manager.get_latest(Agent::Utils::make_host_id(Agent::Utils::get_computer_name() ), STAT_CPU_CORES, &sample); }) );

    EXPECT_EQ(sample.value_vec.size(),                GetActiveProcessorCount(ALL_PROCESSOR_GROUPS) );
    EXPECT_EQ(board.data_manager.get_hosts()[0].descriptor.name, Agent::Utils::get_computer_name() );
    // The graphics card's two stats are only there if the PC has one.
    EXPECT_GE(board.data_manager.get_hosts()[0].descriptor.stat_vec.size(), 7u);
    EXPECT_EQ(agent.get_status().state,               Agent::AgentState::CONNECTED);

    board.connection_manager.set_sample_rate(10);

    EXPECT_TRUE(board.run_until([&] { return agent.get_status().sample_rate_hz == 10; }) );
}

TEST(PcLink, GreysAPcThatLeavesAndRevivesItOnReturn)
{
    BoardFixture                     board;
    Agent::BoardTcpConnectionManager agent(board.make_direct_settings() );

    agent.start();
    ASSERT_TRUE(board.run_until([&] { return board.has_host(/* in_is_stale */ false); }) );

    agent.stop();
    EXPECT_TRUE(board.run_until([&] { return board.has_host(/* in_is_stale */ true); }) );

    agent.start();
    EXPECT_TRUE(board.run_until([&] { return board.has_host(/* in_is_stale */ false); }) );
}

TEST(PcLink, TheAgentNoticesTheBoardLeavingAndComesBack)
{
    BoardFixture                     board;
    const uint16_t                   port  = board.connection_manager.get_tcp_port();
    Agent::BoardTcpConnectionManager agent(board.make_direct_settings() );

    agent.start();
    ASSERT_TRUE(board.run_until([&] { return board.has_host(/* in_is_stale */ false); }) );

    board.connection_manager.stop();
    EXPECT_TRUE(board.has_host(/* in_is_stale */ true) );
    EXPECT_TRUE(board.run_until([&] { return agent.get_status().state != Agent::AgentState::CONNECTED; }) );

    board.connection_manager.start({"127.0.0.1", 0, port});
    EXPECT_TRUE(board.run_until([&] { return board.has_host(/* in_is_stale */ false); }) );
}

TEST(PcLink, FindsTheBoardBySearching)
{
    BoardFixture                     board;
    Agent::BoardTcpConnectionManager agent({"", 0, "127.0.0.1", board.connection_manager.get_discovery_port()});

    agent.start();

    EXPECT_TRUE(board.run_until([&] { return board.has_host(/* in_is_stale */ false); }) );
}

TEST(PcLink, DropsAPcThatFallsSilent)
{
    BoardFixture            board;
    Protocol::TcpConnection pc;

    ASSERT_TRUE(announce_over(pc, board.connection_manager.get_tcp_port() ) );
    ASSERT_TRUE(board.run_until([&] { return board.has_host(/* in_is_stale */ false); }) );

    board.skipped_ms = Hosts::HostTcpConnection::SILENCE_LIMIT_MS;

    EXPECT_TRUE(board.run_until([&] { return is_closed(pc); }) );
    EXPECT_TRUE(board.has_host(/* in_is_stale */ true) );
}

TEST(PcLink, DropsAPcThatTalksNonsense)
{
    BoardFixture            board;
    Protocol::TcpConnection pc;
    const uint8_t           nonsense[16] = {};
    uint32_t                n_sent       = 0;

    ASSERT_TRUE(announce_over(pc, board.connection_manager.get_tcp_port() ) );
    ASSERT_TRUE(board.run_until([&] { return board.has_host(/* in_is_stale */ false); }) );

    pc.send_bytes(nonsense, sizeof(nonsense), &n_sent);

    EXPECT_TRUE(board.run_until([&] { return board.has_host(/* in_is_stale */ true); }) );
}

TEST(PcLink, ANewLinkOfAPcReplacesTheOldWithoutGreyingIt)
{
    BoardFixture            board;
    Protocol::TcpConnection first;
    Protocol::TcpConnection second;

    ASSERT_TRUE(announce_over(first, board.connection_manager.get_tcp_port() ) );
    ASSERT_TRUE(board.run_until([&] { return board.has_host(/* in_is_stale */ false); }) );
    ASSERT_TRUE(announce_over(second, board.connection_manager.get_tcp_port() ) );

    EXPECT_TRUE(board.run_until([&] { return is_closed(first); }) );
    EXPECT_TRUE(board.has_host(/* in_is_stale */ false) );
}
