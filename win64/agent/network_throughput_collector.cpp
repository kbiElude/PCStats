#include "network_throughput_collector.h"

#include <winsock2.h>
#include <ws2tcpip.h>

// Need the Winsock headers before them.
#include <iphlpapi.h>
#include <netioapi.h>

PCStats::Win64::Agent::NetworkThroughputCollector::NetworkThroughputCollector()
    :ThroughputCollectorBase(StatId::NETWORK,
                             "Network",
                             "Down",
                             "Up")
{
}

PCStats::Win64::Agent::NetworkThroughputCollector::InterfaceIdVec PCStats::Win64::Agent::NetworkThroughputCollector::find_interfaces()
{
    InterfaceIdVec result;
    MIB_IF_TABLE2* table_ptr = nullptr;

    const DWORD status = ::GetIfTable2(&table_ptr);

    if (status == NO_ERROR)
    {
        for (ULONG n_row = 0; n_row < table_ptr->NumEntries; n_row++)
        {
            const MIB_IF_ROW2& row = table_ptr->Table[n_row];

            if (row.InterfaceAndOperStatusFlags.HardwareInterface &&
                row.OperStatus                                    == IfOperStatusUp)
            {
                result.push_back(row.InterfaceLuid.Value);
            }
        }

        ::FreeMibTable(table_ptr);
    }

    return result;
}

PCStats::Win64::Agent::TransferCountMap PCStats::Win64::Agent::NetworkThroughputCollector::read_counts()
{
    // Listing all interfaces costs far more than reading the few of interest.
    constexpr std::chrono::seconds SEARCH_INTERVAL(2);

    const auto       now    = std::chrono::steady_clock::now();
    TransferCountMap result;

    if (now >= m_next_search)
    {
        m_interface_id_vec = find_interfaces();
        m_next_search      = now + SEARCH_INTERVAL;
    }

    for (const uint64_t interface_id : m_interface_id_vec)
    {
        MIB_IF_ROW2 row = {};

        row.InterfaceLuid.Value = interface_id;

        const DWORD status = ::GetIfEntry2(&row);

        if (status == NO_ERROR)
        {
            result[interface_id] = {row.InOctets,
                                    row.OutOctets};
        }
    }

    return result;
}
