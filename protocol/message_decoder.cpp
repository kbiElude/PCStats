#include "message_decoder.h"

#include <cmath>
#include <cstring>

namespace PCStats::Protocol
{
    static constexpr uint32_t N_BITS_PER_BYTE = 8;
}

void PCStats::Protocol::MessageDecoder::add_bytes(const uint8_t* in_bytes_ptr,
                                                  const uint32_t in_n_bytes)
{
    if (m_failure == DecodeState::NEEDS_MORE)
    {
        m_buffer.insert(m_buffer.end(),
                        in_bytes_ptr,
                        in_bytes_ptr + in_n_bytes);
    }
}

bool PCStats::Protocol::MessageDecoder::decode_announce(PayloadCursor*  inout_cursor_ptr,
                                                        HostDescriptor* out_descriptor_ptr)
{
    uint32_t n_stats = 0;
    bool     result  = false;

    out_descriptor_ptr->id   = read_unsigned(sizeof(uint32_t),
                                             inout_cursor_ptr);
    out_descriptor_ptr->name = read_string  (inout_cursor_ptr);
    n_stats                  = read_unsigned(sizeof(uint8_t),
                                             inout_cursor_ptr);

    result = out_descriptor_ptr->id != 0                       &&
             n_stats                <= WireFormat::N_MAX_STATS;

    for (uint32_t n_stat = 0; n_stat < n_stats && result; n_stat++)
    {
        StatDescriptor stat;
        uint32_t       kind         = 0;
        bool           has_channels = false;

        stat.id        = read_unsigned(sizeof(uint32_t),
                                       inout_cursor_ptr);
        kind           = read_unsigned(sizeof(uint8_t),
                                       inout_cursor_ptr);
        stat.max_value = read_float   (inout_cursor_ptr);
        stat.name      = read_string  (inout_cursor_ptr);
        stat.unit      = read_string  (inout_cursor_ptr);

        has_channels = read_strings(WireFormat::N_MAX_CHANNELS,
                                    inout_cursor_ptr,
                                    &stat.channel_name_vec);

        const bool is_scale_finite = std::isfinite(stat.max_value);

        result = has_channels                                          &&
                 is_scale_finite                                       &&
                 stat.max_value >= 0.0f                                &&
                 kind           <= static_cast<uint32_t>(StatKind::TABLE);

        stat.kind = static_cast<StatKind>(kind);

        out_descriptor_ptr->stat_vec.push_back(stat);
    }

    return result;
}

PCStats::Protocol::DecodeState PCStats::Protocol::MessageDecoder::decode_next(Message* out_message_ptr)
{
    DecodeState result = m_failure;

    if (result          == DecodeState::NEEDS_MORE  &&
        m_buffer.size() >= WireFormat::N_HEADER_BYTES)
    {
        PayloadCursor header;

        header.byte_ptr     = m_buffer.data();
        header.n_bytes_left = WireFormat::N_HEADER_BYTES;

        const uint32_t magic           = read_unsigned(sizeof(uint16_t),
                                                       &header);
        const uint32_t version         = read_unsigned(sizeof(uint8_t),
                                                       &header);
        const uint32_t type            = read_unsigned(sizeof(uint8_t),
                                                       &header);
        const uint32_t n_payload_bytes = read_unsigned(sizeof(uint32_t),
                                                       &header);

        if (magic != WireFormat::MAGIC)
        {
            result = DecodeState::MALFORMED;
        }
        else
        if (version != WireFormat::VERSION)
        {
            result = DecodeState::WRONG_VERSION;
        }
        else
        if (n_payload_bytes >  WireFormat::N_MAX_PAYLOAD_BYTES                     ||
            type            <  static_cast<uint32_t>(MessageType::ANNOUNCE)        ||
            type            >  static_cast<uint32_t>(MessageType::SET_SAMPLE_RATE))
        {
            result = DecodeState::MALFORMED;
        }
        else
        if (m_buffer.size() >= WireFormat::N_HEADER_BYTES + n_payload_bytes)
        {
            PayloadCursor payload;
            Message       message;

            payload.byte_ptr     = m_buffer.data() + WireFormat::N_HEADER_BYTES;
            payload.n_bytes_left = n_payload_bytes;
            message.type         = static_cast<MessageType>(type);

            const bool is_valid = decode_payload(message.type,
                                                 &payload,
                                                 &message);

            // Every byte must have been there, and none left over.
            if (is_valid             &&
                payload.is_intact    &&
                payload.n_bytes_left == 0)
            {
                *out_message_ptr = message;
                result           = DecodeState::MESSAGE;

                m_buffer.erase(m_buffer.begin(),
                               m_buffer.begin() + WireFormat::N_HEADER_BYTES + n_payload_bytes);
            }
            else
            {
                result = DecodeState::MALFORMED;
            }
        }

        if (result == DecodeState::MALFORMED     ||
            result == DecodeState::WRONG_VERSION)
        {
            m_failure = result;

            m_buffer.clear();
        }
    }

    return result;
}

bool PCStats::Protocol::MessageDecoder::decode_payload(const MessageType in_type,
                                                       PayloadCursor*    inout_cursor_ptr,
                                                       Message*          out_message_ptr)
{
    bool result = false;

    switch (in_type)
    {
        case MessageType::ANNOUNCE:
        {
            result = decode_announce(inout_cursor_ptr,
                                     &out_message_ptr->descriptor);

            break;
        }

        case MessageType::DISCOVERY_QUERY:
        {
            result = true;

            break;
        }

        case MessageType::DISCOVERY_REPLY:
        {
            out_message_ptr->tcp_port = static_cast<uint16_t>(read_unsigned(sizeof(uint16_t),
                                                                            inout_cursor_ptr) );
            result                    = (out_message_ptr->tcp_port != 0);

            break;
        }

        case MessageType::SAMPLE:
        {
            result = decode_sample(inout_cursor_ptr,
                                   &out_message_ptr->sample);

            break;
        }

        case MessageType::SET_SAMPLE_RATE:
        {
            out_message_ptr->sample_rate_hz = read_unsigned(sizeof(uint32_t),
                                                            inout_cursor_ptr);
            result                          = (out_message_ptr->sample_rate_hz != 0);

            break;
        }

        default:
        {
            // The header check lets no other type through.
            result = false;

            break;
        }
    }

    return result;
}

bool PCStats::Protocol::MessageDecoder::decode_sample(PayloadCursor* inout_cursor_ptr,
                                                      StatSample*    out_sample_ptr)
{
    uint32_t n_values = 0;
    bool     result   = false;

    out_sample_ptr->host_id = read_unsigned(sizeof(uint32_t),
                                            inout_cursor_ptr);
    out_sample_ptr->stat_id = read_unsigned(sizeof(uint32_t),
                                            inout_cursor_ptr);

    result = read_strings(WireFormat::N_MAX_ROWS,
                          inout_cursor_ptr,
                          &out_sample_ptr->row_name_vec);

    n_values = read_unsigned(sizeof(uint16_t),
                             inout_cursor_ptr);

    if (n_values > WireFormat::N_MAX_VALUES)
    {
        result = false;
    }

    for (uint32_t n_value = 0; n_value < n_values && result; n_value++)
    {
        const float value = read_float(inout_cursor_ptr);

        result = std::isfinite(value);

        out_sample_ptr->value_vec.push_back(value);
    }

    return result;
}

float PCStats::Protocol::MessageDecoder::read_float(PayloadCursor* inout_cursor_ptr)
{
    float result = 0.0f;

    const uint32_t bits = read_unsigned(sizeof(uint32_t),
                                        inout_cursor_ptr);

    std::memcpy(&result,
                &bits,
                sizeof(result) );

    return result;
}

std::string PCStats::Protocol::MessageDecoder::read_string(PayloadCursor* inout_cursor_ptr)
{
    std::string result;

    const uint32_t n_bytes = read_unsigned(sizeof(uint8_t),
                                           inout_cursor_ptr);

    if (n_bytes <= WireFormat::N_MAX_STRING_BYTES    &&
        n_bytes <= inout_cursor_ptr->n_bytes_left)
    {
        result.assign(reinterpret_cast<const char*>(inout_cursor_ptr->byte_ptr),
                      n_bytes);

        inout_cursor_ptr->byte_ptr     += n_bytes;
        inout_cursor_ptr->n_bytes_left -= n_bytes;
    }
    else
    {
        inout_cursor_ptr->is_intact = false;
    }

    return result;
}

bool PCStats::Protocol::MessageDecoder::read_strings(const uint32_t in_n_max,
                                                     PayloadCursor* inout_cursor_ptr,
                                                     StringVec*     out_text_vec_ptr)
{
    const uint32_t n_texts = read_unsigned(sizeof(uint8_t),
                                           inout_cursor_ptr);
    const bool     result  = (n_texts <= in_n_max);

    if (result)
    {
        for (uint32_t n_text = 0; n_text < n_texts; n_text++)
        {
            const std::string text = read_string(inout_cursor_ptr);

            out_text_vec_ptr->push_back(text);
        }
    }

    return result;
}

uint32_t PCStats::Protocol::MessageDecoder::read_unsigned(const uint32_t in_n_bytes,
                                                          PayloadCursor* inout_cursor_ptr)
{
    uint32_t result = 0;

    if (in_n_bytes <= inout_cursor_ptr->n_bytes_left)
    {
        for (uint32_t n_byte = 0; n_byte < in_n_bytes; n_byte++)
        {
            result |= static_cast<uint32_t>(inout_cursor_ptr->byte_ptr[n_byte]) << (n_byte * N_BITS_PER_BYTE);
        }

        inout_cursor_ptr->byte_ptr     += in_n_bytes;
        inout_cursor_ptr->n_bytes_left -= in_n_bytes;
    }
    else
    {
        inout_cursor_ptr->is_intact    = false;
        inout_cursor_ptr->n_bytes_left = 0;
    }

    return result;
}
