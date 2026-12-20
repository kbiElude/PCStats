#include "host_udp_discovery_handler.h"

#include "../../protocol/message_decoder.h"
#include "../../protocol/message_encoder.h"
#include "../../protocol/native_socket.h"

PCStats::Device::Hosts::HostUdpDiscoveryHandler::HostUdpDiscoveryHandler()
{
    Protocol::Utils::start_sockets();
}

PCStats::Device::Hosts::HostUdpDiscoveryHandler::~HostUdpDiscoveryHandler()
{
    close_handler                 ();
    Protocol::Utils::stop_sockets();
}

void PCStats::Device::Hosts::HostUdpDiscoveryHandler::answer_queries(const uint16_t in_tcp_port)
{
    constexpr uint32_t N_DATAGRAM_BYTES = 64;
    constexpr uint32_t N_MAX_DATAGRAMS  = 8;

    bool has_datagram = (m_socket != Protocol::Utils::NO_SOCKET);

    for (uint32_t n_datagram = 0; n_datagram < N_MAX_DATAGRAMS && has_datagram; n_datagram++)
    {
        uint8_t                 datagram_u8vec64[N_DATAGRAM_BYTES];
        sockaddr_in             sender        = {};
        Protocol::AddressLength sender_length = sizeof(sender);

        const int n_received = static_cast<int>(::recvfrom(static_cast<Protocol::NativeSocket>(m_socket),
                                                           reinterpret_cast<char*>(datagram_u8vec64),
                                                           N_DATAGRAM_BYTES,
                                                           0,
                                                           reinterpret_cast<sockaddr*>(&sender),
                                                           &sender_length) );

        has_datagram = (n_received > 0);

        if (has_datagram)
        {
            Protocol::MessageDecoder decoder;
            Protocol::Message        message;

            decoder.add_bytes(datagram_u8vec64,
                              static_cast<uint32_t>(n_received) );

            const Protocol::DecodeState state = decoder.decode_next(&message);

            if (state        == Protocol::DecodeState::MESSAGE         &&
                message.type == Protocol::MessageType::DISCOVERY_QUERY)
            {
                Protocol::ByteVec reply;

                const bool is_encoded = Protocol::MessageEncoder::encode_discovery_reply(in_tcp_port,
                                                                                         &reply);

                if (is_encoded)
                {
                    ::sendto(static_cast<Protocol::NativeSocket>(m_socket),
                             reinterpret_cast<const char*>(reply.data() ),
                             static_cast<int>(reply.size() ),
                             0,
                             reinterpret_cast<const sockaddr*>(&sender),
                             sender_length);
                }
            }
        }
    }
}

void PCStats::Device::Hosts::HostUdpDiscoveryHandler::close_handler()
{
    if (m_socket != Protocol::Utils::NO_SOCKET)
    {
        Protocol::Utils::close_socket(m_socket);

        m_socket = Protocol::Utils::NO_SOCKET;
    }
}

uint16_t PCStats::Device::Hosts::HostUdpDiscoveryHandler::get_port() const
{
    uint16_t result = 0;

    if (m_socket != Protocol::Utils::NO_SOCKET)
    {
        result = Protocol::Utils::get_bound_port(m_socket);
    }

    return result;
}

bool PCStats::Device::Hosts::HostUdpDiscoveryHandler::is_open() const
{
    return (m_socket != Protocol::Utils::NO_SOCKET);
}

bool PCStats::Device::Hosts::HostUdpDiscoveryHandler::open(const std::string& in_ip_address,
                                                           const uint16_t     in_port)
{
    close_handler();

    m_socket = Protocol::Utils::open_bound_socket(SOCK_DGRAM,
                                                  in_ip_address,
                                                  in_port);

    return is_open();
}
