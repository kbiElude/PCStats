#pragma once

#include <cstdint>
#include <string>

#include "types.h"

namespace PCStats::Protocol
{
    // Turns messages into frames. Each call replaces the output; it returns false, leaving the output empty, if the
    // content exceeds what the wire format allows. Strings that are too long are cut instead.
    class MessageEncoder
    {
    public:
        static bool encode_announce       (const HostDescriptor& in_descriptor,
                                           ByteVec*              out_frame_ptr);
        static bool encode_discovery_query(ByteVec*              out_frame_ptr);
        static bool encode_discovery_reply(const uint16_t        in_tcp_port,
                                           ByteVec*              out_frame_ptr);
        static bool encode_sample         (const StatSample&     in_sample,
                                           ByteVec*              out_frame_ptr);
        static bool encode_set_sample_rate(const uint32_t        in_rate_hz,
                                           ByteVec*              out_frame_ptr);

    private:
        static void append_float (const float        in_value,
                                  ByteVec*           inout_bytes_ptr);
        static void append_string(const std::string& in_text,
                                  ByteVec*           inout_bytes_ptr);
        static bool append_strings(const StringVec&   in_text_vec,
                                   const uint32_t     in_n_max,
                                   ByteVec*           inout_bytes_ptr);
        static void append_u16   (const uint16_t     in_value,
                                  ByteVec*           inout_bytes_ptr);
        static void append_u32   (const uint32_t     in_value,
                                  ByteVec*           inout_bytes_ptr);
        static bool make_frame   (const MessageType  in_type,
                                  const ByteVec&     in_payload,
                                  ByteVec*           out_frame_ptr);
    };
}
