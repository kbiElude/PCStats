#include "board_udp_discovery_handler.h"

#include "../../protocol/message_decoder.h"
#include "../../protocol/message_encoder.h"
#include "../../protocol/native_socket.h"
#include "../../protocol/utils.h"
#include <chrono>
#include <thread>

// Needs the Winsock headers of native_socket.h before it.
#include <iphlpapi.h>

PCStats::Win64::Agent::BoardUdpDiscoveryHandler::BoardUdpDiscoveryHandler()
{
    Protocol::Utils::start_sockets();
}

PCStats::Win64::Agent::BoardUdpDiscoveryHandler::~BoardUdpDiscoveryHandler()
{
    Protocol::Utils::stop_sockets();
}

bool PCStats::Win64::Agent::BoardUdpDiscoveryHandler::find_board(const AgentSettings& in_settings,
                                                                 const uint32_t       in_time_limit_ms,
                                                                 BoardAddress*        out_address_ptr)
{
    constexpr std::chrono::milliseconds PAUSE(10);

    bool result = false;

    const intptr_t query_socket = Protocol::Utils::open_bound_socket(SOCK_DGRAM,
                                                                     "0.0.0.0",
                                                                     /* in_port */ 0);

    if (query_socket != Protocol::Utils::NO_SOCKET)
    {
        const BOOL is_enabled = TRUE;
        AddressVec target_vec;

        ::setsockopt(static_cast<Protocol::NativeSocket>(query_socket),
                     SOL_SOCKET,
                     SO_BROADCAST,
                     reinterpret_cast<const char*>(&is_enabled),
                     sizeof(is_enabled) );

        if (in_settings.discovery_ip_address.empty() )
        {
            target_vec = get_broadcast_addresses();
        }
        else
        {
            target_vec = {in_settings.discovery_ip_address};
        }

        for (const std::string& target : target_vec)
        {
            send_query(query_socket,
                       target,
                       in_settings.discovery_port);
        }

        const auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(in_time_limit_ms);

        while (result                           == false    &&
               std::chrono::steady_clock::now() <  deadline)
        {
            constexpr uint32_t N_DATAGRAM_BYTES = 64;

            uint8_t                 datagram_u8vec64[N_DATAGRAM_BYTES];
            sockaddr_in             sender        = {};
            Protocol::AddressLength sender_length = sizeof(sender);

            const int n_received = ::recvfrom(static_cast<Protocol::NativeSocket>(query_socket),
                                              reinterpret_cast<char*>(datagram_u8vec64),
                                              N_DATAGRAM_BYTES,
                                              0,
                                              reinterpret_cast<sockaddr*>(&sender),
                                              &sender_length);

            if (n_received > 0)
            {
                Protocol::MessageDecoder decoder;
                Protocol::Message        message;

                decoder.add_bytes(datagram_u8vec64,
                                  static_cast<uint32_t>(n_received) );

                const Protocol::DecodeState state = decoder.decode_next(&message);

                if (state        == Protocol::DecodeState::MESSAGE         &&
                    message.type == Protocol::MessageType::DISCOVERY_REPLY)
                {
                    char address_array[INET_ADDRSTRLEN] = {};

                    ::inet_ntop(AF_INET,
                                &sender.sin_addr,
                                address_array,
                                sizeof(address_array) );

                    out_address_ptr->ip_address = address_array;
                    out_address_ptr->tcp_port   = message.tcp_port;
                    result                      = true;
                }
            }
            else
            {
                std::this_thread::sleep_for(PAUSE);
            }
        }

        Protocol::Utils::close_socket(query_socket);
    }

    return result;
}

PCStats::Win64::Agent::BoardUdpDiscoveryHandler::AddressVec PCStats::Win64::Agent::BoardUdpDiscoveryHandler::get_broadcast_addresses()
{
    constexpr uint32_t N_ADDRESS_BITS = 32;
    constexpr ULONG    N_BUFFER_BYTES = 64 * 1024;

    std::vector<uint8_t>  buffer_vec (N_BUFFER_BYTES);
    IP_ADAPTER_ADDRESSES* adapter_ptr = reinterpret_cast<IP_ADAPTER_ADDRESSES*>(buffer_vec.data() );
    ULONG                 n_bytes     = N_BUFFER_BYTES;

    // Reaches the network Windows prefers even if the list below is empty.
    AddressVec result = {"255.255.255.255"};

    const ULONG status = ::GetAdaptersAddresses(AF_INET,
                                                0,
                                                nullptr,
                                                adapter_ptr,
                                                &n_bytes);

    if (status != NO_ERROR)
    {
        adapter_ptr = nullptr;
    }

    for (; adapter_ptr != nullptr; adapter_ptr = adapter_ptr->Next)
    {
        if (adapter_ptr->OperStatus == IfOperStatusUp            &&
            adapter_ptr->IfType     != IF_TYPE_SOFTWARE_LOOPBACK)
        {
            for (auto unicast_ptr = adapter_ptr->FirstUnicastAddress; unicast_ptr != nullptr; unicast_ptr = unicast_ptr->Next)
            {
                const sockaddr_in* address_ptr = reinterpret_cast<const sockaddr_in*>(unicast_ptr->Address.lpSockaddr);
                const uint32_t     n_bits      = unicast_ptr->OnLinkPrefixLength;

                if (n_bits > 0              &&
                    n_bits < N_ADDRESS_BITS)
                {
                    const uint32_t host_mask                      = 0xFFFFFFFFu >> n_bits;
                    in_addr        broadcast                      = {};
                    char           address_array[INET_ADDRSTRLEN] = {};

                    broadcast.s_addr = address_ptr->sin_addr.s_addr | ::htonl(host_mask);

                    ::inet_ntop(AF_INET,
                                &broadcast,
                                address_array,
                                sizeof(address_array) );

                    result.push_back(address_array);
                }
            }
        }
    }

    return result;
}

void PCStats::Win64::Agent::BoardUdpDiscoveryHandler::send_query(const intptr_t     in_socket,
                                                                 const std::string& in_ip_address,
                                                                 const uint16_t     in_port)
{
    Protocol::ByteVec query;
    sockaddr_in       target = {};

    target.sin_family = AF_INET;
    target.sin_port   = ::htons(in_port);

    const bool is_address_valid = (::inet_pton(AF_INET,
                                               in_ip_address.c_str(),
                                               &target.sin_addr) == 1);
    const bool is_encoded       = Protocol::MessageEncoder::encode_discovery_query(&query);

    if (is_address_valid &&
        is_encoded)
    {
        ::sendto(static_cast<Protocol::NativeSocket>(in_socket),
                 reinterpret_cast<const char*>(query.data() ),
                 static_cast<int>(query.size() ),
                 0,
                 reinterpret_cast<const sockaddr*>(&target),
                 sizeof(target) );
    }
}
