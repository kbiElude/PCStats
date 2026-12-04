#pragma once

#include <cstdint>
#include <map>
#include <memory>
#include <mutex>

#include "sample_aggregator.h"
#include "series_history.h"
#include "types.h"

namespace PCStats::Device::Stats
{
    // Everything received from hosts, and whether they are still heard. Safe to use from any thread: getters
    // hand out copies, and the time is read under the lock, so that it never runs backwards between threads.
    class HostDataManager
    {
    public:
        static constexpr uint32_t REMOVAL_MS = 30000;
        static constexpr uint32_t STALE_MS   = 3000;

        HostDataManager(const ClockFunc& in_clock_func,
                        const uint32_t   in_n_history_columns);

        // Ignored unless the host and the stat have been announced.
        void add_sample   (const Protocol::StatSample&     in_sample);
        void announce_host(const Protocol::HostDescriptor& in_descriptor);
        // Changes with every sample of the stat; zero while there is none.
        uint32_t get_data_serial(const uint32_t    in_host_id,
                                 const uint32_t    in_stat_id) const;
        // False if the stat is not a graph or has no data yet.
        bool get_graph(const uint32_t    in_host_id,
                       const uint32_t    in_stat_id,
                       const GraphSpan   in_span,
                       ChannelValuesVec* out_channel_vec_ptr) const;
        bool get_host (const uint32_t    in_host_id,
                       HostRecord*       out_record_ptr)      const;
        // In the order of first appearance.
        HostRecordVec get_hosts() const;
        // False if the stat has no data yet.
        bool get_latest(const uint32_t        in_host_id,
                        const uint32_t        in_stat_id,
                        Protocol::StatSample* out_sample_ptr) const;
        // Changes whenever the hosts, their stats or their staleness do.
        uint32_t get_revision() const;
        // The link to the host is gone: it is stale until heard again.
        void mark_host_stale(const uint32_t in_host_id);
        // This host is not forgotten however long it is silent; zero for none.
        void pin_host(const uint32_t in_host_id);
        // The bar values since the last such call; false if there were none.
        bool read_and_reset_frame(const uint32_t      in_host_id,
                                  const uint32_t      in_stat_id,
                                  Protocol::ValueVec* out_average_vec_ptr,
                                  Protocol::ValueVec* out_peak_vec_ptr);
        // Marks silent hosts stale and forgets those silent for long.
        void refresh();

    private:
        struct StatData
        {
            // Bar stats only.
            SampleAggregator               aggregator;
            // Graph stats only.
            std::unique_ptr<SeriesHistory> history_ptr;
            Protocol::StatSample           latest;
            uint32_t                       serial      = 0;
        };

        typedef std::map<uint64_t, StatData> StatDataMap;

        // Guarded by the mutex.
        struct State
        {
            StatDataMap        data_map;
            HostRecordVec      host_vec;
            mutable std::mutex mutex;
            uint32_t           pinned_host_id = 0;
            uint32_t           revision       = 0;
        };

        // All of these expect the mutex to be held.
        const StatData* find_data_ptr  (const uint32_t                  in_host_id,
                                        const uint32_t                  in_stat_id) const;
        HostRecord*     find_record_ptr(const uint32_t                  in_host_id);
        void            hear           (const uint32_t                  in_now_ms,
                                        HostRecord*                     inout_record_ptr);
        void            remove_data    (const uint32_t                  in_host_id);
        void            store_sample   (const Protocol::StatDescriptor& in_stat,
                                        const Protocol::StatSample&     in_sample,
                                        const uint32_t                  in_now_ms);

        static bool     has_same_layout(const Protocol::HostDescriptor& in_first,
                                        const Protocol::HostDescriptor& in_second);
        static uint64_t make_key       (const uint32_t                  in_host_id,
                                        const uint32_t                  in_stat_id);

        const ClockFunc m_clock_func;
        const uint32_t  m_n_history_columns;
        State           m_state;
    };
}
