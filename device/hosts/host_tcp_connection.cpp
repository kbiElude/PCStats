#include "host_tcp_connection.h"

#include <chrono>
#include <cstdlib>

#ifdef ESP_PLATFORM
    #include <esp_pthread.h>
#endif

#include "../../protocol/message_encoder.h"

PCStats::Device::Hosts::HostTcpConnection::HostTcpConnection(const intptr_t          in_socket,
                                                             Stats::HostDataManager& in_data_manager,
                                                             const Stats::ClockFunc& in_clock_func,
                                                             const uint32_t          in_sample_rate_hz)
    :m_channel       (m_connection),
     m_clock_func    (in_clock_func),
     m_data_manager  (in_data_manager),
     m_wanted_rate_hz(in_sample_rate_hz)
{
    m_connection.attach  (in_socket);
    configure_next_thread();

    m_thread = std::thread(&HostTcpConnection::run,
                           this);
}

PCStats::Device::Hosts::HostTcpConnection::~HostTcpConnection()
{
    m_is_stopping = true;

    m_thread.join();
}

void PCStats::Device::Hosts::HostTcpConnection::configure_next_thread()
{
#ifdef ESP_PLATFORM
    constexpr int    CORE_WITHOUT_UI = 0;
    constexpr size_t N_STACK_BYTES   = 8192;

    esp_pthread_cfg_t config = ::esp_pthread_get_default_config();

    // The UI loop runs on the other core.
    config.pin_to_core = CORE_WITHOUT_UI;
    config.stack_size  = N_STACK_BYTES;
    config.thread_name = "connection";

    ::esp_pthread_set_cfg(&config);
#endif
}

uint32_t PCStats::Device::Hosts::HostTcpConnection::get_host_id() const
{
    return m_host_id;
}

bool PCStats::Device::Hosts::HostTcpConnection::handle_message(const Protocol::Message& in_message)
{
    const uint32_t host_id = m_host_id;
    bool           result  = true;

    switch (in_message.type)
    {
        case Protocol::MessageType::ANNOUNCE:
        {
            // A link stays that of one PC.
            result = host_id == 0                        ||
                     host_id == in_message.descriptor.id;

            if (result)
            {
                m_data_manager.announce_host(in_message.descriptor);

                m_host_id = in_message.descriptor.id;
            }

            break;
        }

        case Protocol::MessageType::SAMPLE:
        {
            if (host_id != 0)
            {
                Protocol::StatSample sample = in_message.sample;

                sample.host_id = host_id;

                m_data_manager.add_sample(sample);
            }

            break;
        }

        // Not for a PC to send here.
        case Protocol::MessageType::DISCOVERY_QUERY:
        case Protocol::MessageType::DISCOVERY_REPLY:
        case Protocol::MessageType::SET_SAMPLE_RATE:
        {
            result = false;

            break;
        }

        default:
        {
            ::abort();
        }
    }

    return result;
}

bool PCStats::Device::Hosts::HostTcpConnection::is_finished() const
{
    return m_is_finished;
}

void PCStats::Device::Hosts::HostTcpConnection::run()
{
    constexpr std::chrono::milliseconds PAUSE(5);

    bool                 is_alive      = true;
    uint32_t             last_heard_ms = m_clock_func();
    Protocol::MessageVec message_vec;
    uint32_t             sent_rate_hz  = 0;

    while (m_is_stopping == false &&
           is_alive)
    {
        const uint32_t wanted_rate_hz = m_wanted_rate_hz;
        uint32_t       n_sent         = 0;

        is_alive = m_channel.receive_messages(&message_vec);

        for (const Protocol::Message& message : message_vec)
        {
            const bool is_accepted = handle_message(message);

            if (is_accepted == false)
            {
                is_alive = false;

                break;
            }
        }

        const uint32_t now_ms = m_clock_func();

        if (message_vec.empty() == false)
        {
            last_heard_ms = now_ms;
        }

        if (now_ms - last_heard_ms >= SILENCE_LIMIT_MS)
        {
            is_alive = false;
        }

        if (is_alive)
        {
            const bool has_queued = m_channel.has_queued_bytes();

            if (wanted_rate_hz != sent_rate_hz &&
                has_queued     == false)
            {
                Protocol::ByteVec frame;

                const bool is_encoded = Protocol::MessageEncoder::encode_set_sample_rate(wanted_rate_hz,
                                                                                         &frame);

                if (is_encoded)
                {
                    m_channel.queue_frame(frame);
                }

                sent_rate_hz = wanted_rate_hz;
            }

            is_alive = m_channel.send_queued(&n_sent);
        }

        std::this_thread::sleep_for(PAUSE);
    }

    m_connection.close_connection();

    m_is_finished = true;
}

void PCStats::Device::Hosts::HostTcpConnection::set_sample_rate(const uint32_t in_rate_hz)
{
    m_wanted_rate_hz = in_rate_hz;
}
