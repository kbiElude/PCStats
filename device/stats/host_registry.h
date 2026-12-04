#pragma once

#include <cstdint>
#include <map>
#include <memory>

#include "series_history.h"
#include "types.h"

namespace PCStats::Device::Stats
{
    // The known PCs, the data received from each and whether they are still heard.
    class HostRegistry
    {
    public:
        static constexpr uint32_t REMOVAL_MS = 30000;
        static constexpr uint32_t STALE_MS   = 3000;

        void apply(const StatsUpdate& in_update,
                   const uint32_t     in_now_ms);
        // Null if the stat is not a graph or has no data yet.
        const SeriesHistory* find_history_ptr(const uint32_t in_host_id,
                                              const uint32_t in_stat_id) const;
        const HostRecord*    find_host_ptr   (const uint32_t in_host_id) const;
        // Null if the stat has no data yet.
        const StatSample*    find_latest_ptr (const uint32_t in_host_id,
                                              const uint32_t in_stat_id) const;
        // In the order of first appearance.
        const HostRecordVec& get_hosts   () const;
        // Changes whenever the PCs, their stats or their staleness do.
        uint32_t get_revision() const;
        // Marks silent PCs stale and forgets those silent for long, except the one to keep.
        void refresh(const uint32_t in_now_ms,
                     const uint32_t in_kept_host_id);

    private:
        struct StatData
        {
            std::unique_ptr<SeriesHistory> history_ptr;
            StatSample                     latest;
        };

        typedef std::map<uint64_t, StatData> StatDataMap;

        void                  apply_announcement(const HostDescriptor& in_descriptor,
                                                 const uint32_t        in_now_ms);
        void                  apply_sample      (const StatSample&     in_sample,
                                                 const uint32_t        in_now_ms);
        HostRecord*           find_record_ptr   (const uint32_t        in_host_id);
        const StatData*       find_data_ptr     (const uint32_t        in_host_id,
                                                 const uint32_t        in_stat_id) const;
        void                  hear              (const uint32_t        in_now_ms,
                                                 HostRecord*           inout_record_ptr);
        void                  remove_data       (const uint32_t        in_host_id);

        static bool     has_same_layout(const HostDescriptor& in_first,
                                        const HostDescriptor& in_second);
        static uint64_t make_key       (const uint32_t        in_host_id,
                                        const uint32_t        in_stat_id);

        StatDataMap   m_data_map;
        HostRecordVec m_host_vec;
        uint32_t      m_revision = 0;
    };
}
