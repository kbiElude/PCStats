#include <gtest/gtest.h>

#include <cmath>
#include <random>
#include <string>

#include "protocol/message_decoder.h"
#include "protocol/message_encoder.h"

namespace Protocol = PCStats::Protocol;

namespace
{
    // Byte offsets within a frame.
    constexpr size_t OFFSET_MAGIC   = 0;
    constexpr size_t OFFSET_VERSION = 2;
    constexpr size_t OFFSET_TYPE    = 3;
    constexpr size_t OFFSET_LENGTH  = 4;

    Protocol::HostDescriptor make_descriptor()
    {
        Protocol::HostDescriptor result;

        result.id       = 0x12345678;
        result.name     = "DESKTOP";
        result.stat_vec = { {{},                1, Protocol::StatKind::BARS,  100.0f, "CPU cores", "%"},
                            {{"Read", "Write"}, 5, Protocol::StatKind::GRAPH, 0.0f,   "Disk",      "MB/s"} };

        return result;
    }

    Protocol::StatSample make_sample()
    {
        return {7, {"chrome", "devenv"}, 11, {1.5f, 200.0f, 0.5f, -3.0f}};
    }

    Protocol::ByteVec make_sample_frame()
    {
        Protocol::ByteVec result;

        EXPECT_TRUE(Protocol::MessageEncoder::encode_sample(make_sample(), &result) );

        return result;
    }

    Protocol::DecodeState decode(const Protocol::ByteVec& in_bytes,
                                 Protocol::Message*       out_message_ptr)
    {
        Protocol::MessageDecoder decoder;

        decoder.add_bytes(in_bytes.data(),
                          static_cast<uint32_t>(in_bytes.size() ) );

        return decoder.decode_next(out_message_ptr);
    }

    Protocol::DecodeState decode(const Protocol::ByteVec& in_bytes)
    {
        Protocol::Message message;

        return decode(in_bytes, &message);
    }
}

TEST(MessageCodec, CarriesAnAnnouncement)
{
    Protocol::ByteVec frame;
    Protocol::Message message;

    ASSERT_TRUE(Protocol::MessageEncoder::encode_announce(make_descriptor(), &frame) );
    ASSERT_EQ  (decode(frame, &message), Protocol::DecodeState::MESSAGE);
    ASSERT_EQ  (message.type,            Protocol::MessageType::ANNOUNCE);

    EXPECT_EQ(message.descriptor.id,                              0x12345678u);
    EXPECT_EQ(message.descriptor.name,                            "DESKTOP");
    ASSERT_EQ(message.descriptor.stat_vec.size(),                 2u);
    EXPECT_EQ(message.descriptor.stat_vec[0].max_value,           100.0f);
    EXPECT_EQ(message.descriptor.stat_vec[0].kind,                Protocol::StatKind::BARS);
    EXPECT_EQ(message.descriptor.stat_vec[1].unit,                "MB/s");
    EXPECT_EQ(message.descriptor.stat_vec[1].channel_name_vec[1], "Write");
}

TEST(MessageCodec, CarriesASample)
{
    Protocol::Message message;

    ASSERT_EQ(decode(make_sample_frame(), &message), Protocol::DecodeState::MESSAGE);

    EXPECT_EQ(message.sample.host_id,      7u);
    EXPECT_EQ(message.sample.stat_id,      11u);
    EXPECT_EQ(message.sample.row_name_vec, make_sample().row_name_vec);
    EXPECT_EQ(message.sample.value_vec,    make_sample().value_vec);
}

TEST(MessageCodec, CarriesTheShortMessages)
{
    Protocol::ByteVec frame;
    Protocol::Message message;

    ASSERT_TRUE(Protocol::MessageEncoder::encode_set_sample_rate(45, &frame) );
    ASSERT_EQ  (decode(frame, &message), Protocol::DecodeState::MESSAGE);
    EXPECT_EQ  (message.sample_rate_hz,  45u);

    ASSERT_TRUE(Protocol::MessageEncoder::encode_discovery_query(&frame) );
    ASSERT_EQ  (decode(frame, &message), Protocol::DecodeState::MESSAGE);
    EXPECT_EQ  (message.type,            Protocol::MessageType::DISCOVERY_QUERY);

    ASSERT_TRUE(Protocol::MessageEncoder::encode_discovery_reply(47801, &frame) );
    ASSERT_EQ  (decode(frame, &message), Protocol::DecodeState::MESSAGE);
    EXPECT_EQ  (message.tcp_port,        47801);
}

TEST(MessageCodec, PutsFramesTogetherFromSingleBytes)
{
    const Protocol::ByteVec  frame = make_sample_frame();
    Protocol::MessageDecoder decoder;
    Protocol::Message        message;
    uint32_t                 n_messages = 0;

    for (uint32_t n_frame = 0; n_frame < 3; n_frame++)
    {
        for (const uint8_t byte : frame)
        {
            decoder.add_bytes(&byte, 1);

            if (decoder.decode_next(&message) == Protocol::DecodeState::MESSAGE)
            {
                n_messages++;
            }
        }
    }

    EXPECT_EQ(n_messages, 3u);
}

TEST(MessageCodec, SeparatesFramesReceivedTogether)
{
    Protocol::ByteVec        bytes  = make_sample_frame();
    const Protocol::ByteVec  second = make_sample_frame();
    Protocol::MessageDecoder decoder;
    Protocol::Message        message;

    bytes.insert     (bytes.end(), second.begin(), second.end() );
    decoder.add_bytes(bytes.data(), static_cast<uint32_t>(bytes.size() ) );

    EXPECT_EQ(decoder.decode_next(&message), Protocol::DecodeState::MESSAGE);
    EXPECT_EQ(decoder.decode_next(&message), Protocol::DecodeState::MESSAGE);
    EXPECT_EQ(decoder.decode_next(&message), Protocol::DecodeState::NEEDS_MORE);
}

TEST(MessageCodec, RejectsABrokenHeader)
{
    Protocol::ByteVec frame = make_sample_frame();

    frame[OFFSET_MAGIC] ^= 1;
    EXPECT_EQ(decode(frame), Protocol::DecodeState::MALFORMED);

    frame = make_sample_frame();
    frame[OFFSET_VERSION]++;
    EXPECT_EQ(decode(frame), Protocol::DecodeState::WRONG_VERSION);

    frame = make_sample_frame();
    frame[OFFSET_TYPE] = 99;
    EXPECT_EQ(decode(frame), Protocol::DecodeState::MALFORMED);

    // A length nobody may announce is refused before the payload arrives.
    frame = make_sample_frame();
    frame[OFFSET_LENGTH + 3] = 0x7F;
    frame.resize(Protocol::WireFormat::N_HEADER_BYTES);
    EXPECT_EQ   (decode(frame), Protocol::DecodeState::MALFORMED);
}

TEST(MessageCodec, RejectsAPayloadThatDoesNotMatchItsLength)
{
    Protocol::ByteVec frame = make_sample_frame();

    frame[OFFSET_LENGTH]--;
    EXPECT_EQ(decode(frame), Protocol::DecodeState::MALFORMED);

    frame = make_sample_frame();
    frame[OFFSET_LENGTH]++;
    frame.push_back(0);
    EXPECT_EQ      (decode(frame), Protocol::DecodeState::MALFORMED);
}

TEST(MessageCodec, RejectsValuesOutOfRange)
{
    Protocol::ByteVec frame = make_sample_frame();

    // The last value becomes a NaN.
    frame[frame.size() - 1] = 0x7F;
    frame[frame.size() - 2] = 0xC0;
    EXPECT_EQ(decode(frame), Protocol::DecodeState::MALFORMED);

    // A rate of zero.
    ASSERT_TRUE(Protocol::MessageEncoder::encode_set_sample_rate(0, &frame) );
    EXPECT_EQ  (decode(frame), Protocol::DecodeState::MALFORMED);
}

TEST(MessageCodec, DecodesNothingAfterARejection)
{
    Protocol::ByteVec        bad  = make_sample_frame();
    const Protocol::ByteVec  good = make_sample_frame();
    Protocol::MessageDecoder decoder;
    Protocol::Message        message;

    bad[OFFSET_MAGIC] ^= 1;

    decoder.add_bytes(bad.data(), static_cast<uint32_t>(bad.size() ) );
    EXPECT_EQ        (decoder.decode_next(&message), Protocol::DecodeState::MALFORMED);
    decoder.add_bytes(good.data(), static_cast<uint32_t>(good.size() ) );
    EXPECT_EQ        (decoder.decode_next(&message), Protocol::DecodeState::MALFORMED);
}

TEST(MessageCodec, RefusesToEncodeWhatWouldBeRejected)
{
    Protocol::HostDescriptor descriptor = make_descriptor();
    Protocol::StatSample     sample     = make_sample();
    Protocol::ByteVec        frame;

    descriptor.id = 0;
    EXPECT_FALSE(Protocol::MessageEncoder::encode_announce(descriptor, &frame) );

    descriptor = make_descriptor();
    descriptor.stat_vec.resize(Protocol::WireFormat::N_MAX_STATS + 1);
    EXPECT_FALSE(Protocol::MessageEncoder::encode_announce(descriptor, &frame) );

    sample.value_vec.assign(Protocol::WireFormat::N_MAX_VALUES + 1, 0.0f);
    EXPECT_FALSE(Protocol::MessageEncoder::encode_sample(sample, &frame) );

    sample.value_vec = {NAN};
    EXPECT_FALSE(Protocol::MessageEncoder::encode_sample(sample, &frame) );
    EXPECT_TRUE (frame.empty() );
}

TEST(MessageCodec, CutsLongNamesBetweenCharacters)
{
    Protocol::HostDescriptor descriptor = make_descriptor();
    Protocol::ByteVec        frame;
    Protocol::Message        message;

    // 63 bytes, then a two byte character across the limit.
    descriptor.name = std::string(63, 'a') + "\xC5\x82" + "tail";

    ASSERT_TRUE(Protocol::MessageEncoder::encode_announce(descriptor, &frame) );
    ASSERT_EQ  (decode(frame, &message), Protocol::DecodeState::MESSAGE);
    EXPECT_EQ  (message.descriptor.name, std::string(63, 'a') );
}

TEST(MessageCodec, SurvivesRandomDamage)
{
    constexpr uint32_t N_ROUNDS = 20000;

    Protocol::ByteVec announce;
    std::mt19937      random(1);

    ASSERT_TRUE(Protocol::MessageEncoder::encode_announce(make_descriptor(), &announce) );

    const Protocol::ByteVec original_array[] = {announce, make_sample_frame()};

    for (uint32_t n_round = 0; n_round < N_ROUNDS; n_round++)
    {
        Protocol::ByteVec frame = original_array[n_round % 2];

        for (uint32_t n_change = 0; n_change <= n_round % 4; n_change++)
        {
            // Past the magic, so that the damage reaches the payload.
            const size_t offset = OFFSET_LENGTH + random() % (frame.size() - OFFSET_LENGTH);

            frame[offset] = static_cast<uint8_t>(random() );
        }

        Protocol::Message           message;
        const Protocol::DecodeState state = decode(frame, &message);

        if (state == Protocol::DecodeState::MESSAGE)
        {
            EXPECT_LE(message.sample.value_vec.size(),    Protocol::WireFormat::N_MAX_VALUES);
            EXPECT_LE(message.descriptor.stat_vec.size(), Protocol::WireFormat::N_MAX_STATS);
        }
    }
}
