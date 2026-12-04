#pragma once

#include <cstdint>
#include <string>

#include "types.h"

namespace PCStats::Protocol
{
    // Collects received bytes and turns them back into messages, trusting none of them. After a frame has been
    // rejected nothing more is decoded: the connection is to be dropped.
    class MessageDecoder
    {
    public:
        void add_bytes(const uint8_t* in_bytes_ptr,
                       const uint32_t in_n_bytes);
        // The output is filled in only for MESSAGE.
        DecodeState decode_next(Message* out_message_ptr);

    private:
        // What is left of a payload. Reading past its end yields zeros and marks it broken.
        struct PayloadCursor
        {
            const uint8_t* byte_ptr     = nullptr;
            bool           is_intact    = true;
            uint32_t       n_bytes_left = 0;
        };

        static bool        decode_announce(PayloadCursor*     inout_cursor_ptr,
                                           HostDescriptor*    out_descriptor_ptr);
        static bool        decode_payload (const MessageType  in_type,
                                           PayloadCursor*     inout_cursor_ptr,
                                           Message*           out_message_ptr);
        static bool        decode_sample  (PayloadCursor*     inout_cursor_ptr,
                                           StatSample*        out_sample_ptr);
        static float       read_float     (PayloadCursor*     inout_cursor_ptr);
        static std::string read_string    (PayloadCursor*     inout_cursor_ptr);
        static bool        read_strings   (const uint32_t     in_n_max,
                                           PayloadCursor*     inout_cursor_ptr,
                                           StringVec*         out_text_vec_ptr);
        static uint32_t    read_unsigned  (const uint32_t     in_n_bytes,
                                           PayloadCursor*     inout_cursor_ptr);

        ByteVec     m_buffer;
        // NEEDS_MORE: nothing has been rejected.
        DecodeState m_failure = DecodeState::NEEDS_MORE;
    };
}
