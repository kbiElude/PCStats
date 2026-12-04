#include "message_encoder.h"

#include <cmath>
#include <cstring>

namespace PCStats::Protocol
{
    static constexpr uint32_t N_BITS_PER_BYTE = 8;
}

void PCStats::Protocol::MessageEncoder::append_float(const float in_value,
                                                     ByteVec*    inout_bytes_ptr)
{
    uint32_t bits = 0;

    std::memcpy(&bits,
                &in_value,
                sizeof(bits) );

    append_u32(bits,
               inout_bytes_ptr);
}

void PCStats::Protocol::MessageEncoder::append_string(const std::string& in_text,
                                                      ByteVec*           inout_bytes_ptr)
{
    constexpr uint8_t UTF8_CONTINUATION_BITS = 0x80;
    constexpr uint8_t UTF8_CONTINUATION_MASK = 0xC0;

    size_t n_bytes = in_text.size();

    if (n_bytes > WireFormat::N_MAX_STRING_BYTES)
    {
        n_bytes = WireFormat::N_MAX_STRING_BYTES;

        // Not inside a UTF-8 character.
        while (n_bytes                                                          >  0                      &&
               (static_cast<uint8_t>(in_text[n_bytes]) & UTF8_CONTINUATION_MASK) == UTF8_CONTINUATION_BITS)
        {
            n_bytes--;
        }
    }

    inout_bytes_ptr->push_back(static_cast<uint8_t>(n_bytes) );
    inout_bytes_ptr->insert   (inout_bytes_ptr->end(),
                               in_text.begin       (),
                               in_text.begin       () + n_bytes);
}

bool PCStats::Protocol::MessageEncoder::append_strings(const StringVec& in_text_vec,
                                                       const uint32_t   in_n_max,
                                                       ByteVec*         inout_bytes_ptr)
{
    const bool result = (in_text_vec.size() <= in_n_max);

    if (result)
    {
        inout_bytes_ptr->push_back(static_cast<uint8_t>(in_text_vec.size() ) );

        for (const std::string& text : in_text_vec)
        {
            append_string(text,
                          inout_bytes_ptr);
        }
    }

    return result;
}

void PCStats::Protocol::MessageEncoder::append_u16(const uint16_t in_value,
                                                   ByteVec*       inout_bytes_ptr)
{
    inout_bytes_ptr->push_back(static_cast<uint8_t>(in_value) );
    inout_bytes_ptr->push_back(static_cast<uint8_t>(in_value >> N_BITS_PER_BYTE) );
}

void PCStats::Protocol::MessageEncoder::append_u32(const uint32_t in_value,
                                                   ByteVec*       inout_bytes_ptr)
{
    for (uint32_t n_byte = 0; n_byte < sizeof(uint32_t); n_byte++)
    {
        inout_bytes_ptr->push_back(static_cast<uint8_t>(in_value >> (n_byte * N_BITS_PER_BYTE) ) );
    }
}

bool PCStats::Protocol::MessageEncoder::encode_announce(const HostDescriptor& in_descriptor,
                                                        ByteVec*              out_frame_ptr)
{
    ByteVec payload;

    bool result = in_descriptor.id              != 0                       &&
                  in_descriptor.stat_vec.size() <= WireFormat::N_MAX_STATS;

    out_frame_ptr->clear();

    if (result)
    {
        append_u32       (in_descriptor.id,
                          &payload);
        append_string    (in_descriptor.name,
                          &payload);
        payload.push_back(static_cast<uint8_t>(in_descriptor.stat_vec.size() ) );

        for (const StatDescriptor& stat : in_descriptor.stat_vec)
        {
            const bool is_scale_valid = std::isfinite(stat.max_value);
            bool       has_channels   = false;

            append_u32       (stat.id,
                              &payload);
            payload.push_back(static_cast<uint8_t>(stat.kind) );
            append_float     (stat.max_value,
                              &payload);
            append_string    (stat.name,
                              &payload);
            append_string    (stat.unit,
                              &payload);

            has_channels = append_strings(stat.channel_name_vec,
                                          WireFormat::N_MAX_CHANNELS,
                                          &payload);

            if (has_channels   == false ||
                is_scale_valid == false ||
                stat.max_value <  0.0f)
            {
                result = false;
            }
        }
    }

    if (result)
    {
        result = make_frame(MessageType::ANNOUNCE,
                            payload,
                            out_frame_ptr);
    }

    return result;
}

bool PCStats::Protocol::MessageEncoder::encode_discovery_query(ByteVec* out_frame_ptr)
{
    return make_frame(MessageType::DISCOVERY_QUERY,
                      ByteVec(),
                      out_frame_ptr);
}

bool PCStats::Protocol::MessageEncoder::encode_discovery_reply(const uint16_t in_tcp_port,
                                                               ByteVec*       out_frame_ptr)
{
    ByteVec payload;

    append_u16(in_tcp_port,
               &payload);

    return make_frame(MessageType::DISCOVERY_REPLY,
                      payload,
                      out_frame_ptr);
}

bool PCStats::Protocol::MessageEncoder::encode_sample(const StatSample& in_sample,
                                                      ByteVec*          out_frame_ptr)
{
    ByteVec payload;
    bool    result  = (in_sample.value_vec.size() <= WireFormat::N_MAX_VALUES);

    out_frame_ptr->clear();

    if (result)
    {
        append_u32(in_sample.host_id,
                   &payload);
        append_u32(in_sample.stat_id,
                   &payload);

        result = append_strings(in_sample.row_name_vec,
                                WireFormat::N_MAX_ROWS,
                                &payload);
    }

    if (result)
    {
        append_u16(static_cast<uint16_t>(in_sample.value_vec.size() ),
                   &payload);

        for (const float value : in_sample.value_vec)
        {
            const bool is_finite = std::isfinite(value);

            append_float(value,
                         &payload);

            if (is_finite == false)
            {
                result = false;
            }
        }
    }

    if (result)
    {
        result = make_frame(MessageType::SAMPLE,
                            payload,
                            out_frame_ptr);
    }

    return result;
}

bool PCStats::Protocol::MessageEncoder::encode_set_sample_rate(const uint32_t in_rate_hz,
                                                               ByteVec*       out_frame_ptr)
{
    ByteVec payload;

    append_u32(in_rate_hz,
               &payload);

    return make_frame(MessageType::SET_SAMPLE_RATE,
                      payload,
                      out_frame_ptr);
}

bool PCStats::Protocol::MessageEncoder::make_frame(const MessageType in_type,
                                                   const ByteVec&    in_payload,
                                                   ByteVec*          out_frame_ptr)
{
    const bool result = (in_payload.size() <= WireFormat::N_MAX_PAYLOAD_BYTES);

    out_frame_ptr->clear();

    if (result)
    {
        append_u16              (WireFormat::MAGIC,
                                 out_frame_ptr);
        out_frame_ptr->push_back(WireFormat::VERSION);
        out_frame_ptr->push_back(static_cast<uint8_t>(in_type) );
        append_u32              (static_cast<uint32_t>(in_payload.size() ),
                                 out_frame_ptr);
        out_frame_ptr->insert   (out_frame_ptr->end(),
                                 in_payload.begin    (),
                                 in_payload.end      () );
    }

    return result;
}
