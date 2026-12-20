#include "gpu_usage_collector.h"

#include <algorithm>
#include <cwchar>
#include <map>
#include <windows.h>

// Need windows.h before them.
#include <dxgi.h>
#include <pdh.h>
#include <pdhmsg.h>

namespace PCStats::Win64::Agent
{
    static constexpr double N_BYTES_PER_GIB = 1024.0 * 1024.0 * 1024.0;
}

PCStats::Win64::Agent::GpuUsageCollector::GpuUsageCollector()
{
    const bool has_adapter = find_adapter();

    if (has_adapter)
    {
        open_query();
    }
}

PCStats::Win64::Agent::GpuUsageCollector::~GpuUsageCollector()
{
    if (m_query != nullptr)
    {
        ::PdhCloseQuery(m_query);
    }
}

void PCStats::Win64::Agent::GpuUsageCollector::append_descriptors(Protocol::StatDescriptorVec* inout_stat_vec_ptr) const
{
    constexpr float MAX_PERCENT = 100.0f;

    if (m_query != nullptr)
    {
        inout_stat_vec_ptr->push_back({{""}, static_cast<uint32_t>(StatId::GPU_LOAD),   Protocol::StatKind::GRAPH, MAX_PERCENT, "GPU load", "%"});
        inout_stat_vec_ptr->push_back({{""}, static_cast<uint32_t>(StatId::GPU_MEMORY), Protocol::StatKind::GRAPH, m_memory_gb, "VRAM",     "GB"});
    }
}

void PCStats::Win64::Agent::GpuUsageCollector::collect(StatSampleVec* inout_sample_vec_ptr)
{
    constexpr double MAX_PERCENT = 100.0;

    bool is_collected = false;

    if (m_query != nullptr)
    {
        is_collected = (::PdhCollectQueryData(m_query) == ERROR_SUCCESS);
    }

    if (is_collected)
    {
        const InstanceVec load_vec   = read_instances(m_load_counter);
        const InstanceVec memory_vec = read_instances(m_memory_counter);

        // Per engine, the shares of all processes added up.
        std::map<std::wstring, double> engine_map;

        double busiest_load = 0.0;
        double n_used_bytes = 0.0;

        for (const auto& [name, load] : load_vec)
        {
            // What follows the tag names the card and the engine; what precedes it, the process.
            const size_t tag_position = name.find(m_adapter_tag);

            if (tag_position != std::wstring::npos)
            {
                engine_map[name.substr(tag_position)] += load;
            }
        }

        for (const auto& [engine, load] : engine_map)
        {
            busiest_load = std::max(busiest_load,
                                    load);
        }

        for (const auto& [name, n_bytes] : memory_vec)
        {
            if (name.find(m_adapter_tag) != std::wstring::npos)
            {
                n_used_bytes += n_bytes;
            }
        }

        const float load      = static_cast<float>(std::min(busiest_load, MAX_PERCENT) );
        const float memory_gb = std::min(static_cast<float>(n_used_bytes / N_BYTES_PER_GIB),
                                         m_memory_gb);

        // Without instances there is nothing to tell, rather than an idle card.
        if (load_vec.empty() == false)
        {
            inout_sample_vec_ptr->push_back({0, {}, static_cast<uint32_t>(StatId::GPU_LOAD), {load}});
        }

        if (memory_vec.empty() == false)
        {
            inout_sample_vec_ptr->push_back({0, {}, static_cast<uint32_t>(StatId::GPU_MEMORY), {memory_gb}});
        }
    }
}

bool PCStats::Win64::Agent::GpuUsageCollector::find_adapter()
{
    constexpr size_t N_TAG_CHARACTERS = 64;

    IDXGIFactory1* factory_ptr  = nullptr;
    size_t         n_most_bytes = 0;

    const HRESULT status = ::CreateDXGIFactory1(__uuidof(IDXGIFactory1),
                                                reinterpret_cast<void**>(&factory_ptr) );

    if (SUCCEEDED(status) )
    {
        IDXGIAdapter1* adapter_ptr = nullptr;

        for (UINT n_adapter = 0; factory_ptr->EnumAdapters1(n_adapter, &adapter_ptr) == S_OK; n_adapter++)
        {
            DXGI_ADAPTER_DESC1 description = {};

            const bool is_described = SUCCEEDED(adapter_ptr->GetDesc1(&description) );

            // A card listed twice has its counters under the first entry.
            if (is_described                                                  &&
                (description.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) == 0         &&
                description.DedicatedVideoMemory                 >  n_most_bytes)
            {
                wchar_t tag_array[N_TAG_CHARACTERS] = {};

                swprintf(tag_array,
                         N_TAG_CHARACTERS,
                         L"luid_0x%08X_0x%08X",
                         static_cast<uint32_t>(description.AdapterLuid.HighPart),
                         static_cast<uint32_t>(description.AdapterLuid.LowPart) );

                m_adapter_tag = tag_array;
                n_most_bytes  = description.DedicatedVideoMemory;
            }

            adapter_ptr->Release();
        }

        factory_ptr->Release();
    }

    m_memory_gb = static_cast<float>(static_cast<double>(n_most_bytes) / N_BYTES_PER_GIB);

    return (n_most_bytes > 0);
}

uint32_t PCStats::Win64::Agent::GpuUsageCollector::get_min_interval_ms() const
{
    return 0;
}

void PCStats::Win64::Agent::GpuUsageCollector::open_query()
{
    PDH_HCOUNTER load_counter   = nullptr;
    PDH_HCOUNTER memory_counter = nullptr;
    PDH_HQUERY   query          = nullptr;

    bool is_ready = (::PdhOpenQueryW(nullptr,
                                     0,
                                     &query) == ERROR_SUCCESS);

    if (is_ready)
    {
        is_ready = (::PdhAddEnglishCounterW(query,
                                            L"\\GPU Engine(*)\\Utilization Percentage",
                                            0,
                                            &load_counter) == ERROR_SUCCESS);
    }

    if (is_ready)
    {
        is_ready = (::PdhAddEnglishCounterW(query,
                                            L"\\GPU Adapter Memory(*)\\Dedicated Usage",
                                            0,
                                            &memory_counter) == ERROR_SUCCESS);
    }

    if (is_ready)
    {
        // Rates need an earlier reading to start from.
        ::PdhCollectQueryData(query);

        m_load_counter   = load_counter;
        m_memory_counter = memory_counter;
        m_query          = query;
    }
    else
    if (query != nullptr)
    {
        ::PdhCloseQuery(query);
    }
}

PCStats::Win64::Agent::GpuUsageCollector::InstanceVec PCStats::Win64::Agent::GpuUsageCollector::read_instances(void* in_counter)
{
    constexpr DWORD FORMAT = PDH_FMT_DOUBLE | PDH_FMT_NOCAP100;

    DWORD       n_bytes     = 0;
    DWORD       n_instances = 0;
    InstanceVec result;

    const PDH_STATUS size_status = ::PdhGetFormattedCounterArrayW(in_counter,
                                                                  FORMAT,
                                                                  &n_bytes,
                                                                  &n_instances,
                                                                  nullptr);

    if (size_status == static_cast<PDH_STATUS>(PDH_MORE_DATA) )
    {
        std::vector<uint8_t>         buffer_vec(n_bytes);
        PDH_FMT_COUNTERVALUE_ITEM_W* item_ptr   = reinterpret_cast<PDH_FMT_COUNTERVALUE_ITEM_W*>(buffer_vec.data() );

        const PDH_STATUS status = ::PdhGetFormattedCounterArrayW(in_counter,
                                                                 FORMAT,
                                                                 &n_bytes,
                                                                 &n_instances,
                                                                 item_ptr);

        if (status == ERROR_SUCCESS)
        {
            for (DWORD n_instance = 0; n_instance < n_instances; n_instance++)
            {
                const PDH_FMT_COUNTERVALUE_ITEM_W& item = item_ptr[n_instance];

                // Instances that have just appeared have no value yet.
                if (item.FmtValue.CStatus == PDH_CSTATUS_VALID_DATA ||
                    item.FmtValue.CStatus == PDH_CSTATUS_NEW_DATA)
                {
                    result.emplace_back(item.szName,
                                        item.FmtValue.doubleValue);
                }
            }
        }
    }

    return result;
}
