#include "disk_throughput_collector.h"

#include <string>

#include <windows.h>

#include <winioctl.h>

PCStats::Win64::Agent::DiskThroughputCollector::DiskThroughputCollector()
    :ThroughputCollectorBase(StatId::DISK,
                             "Disk",
                             "Read",
                             "Write")
{
}

PCStats::Win64::Agent::TransferCountMap PCStats::Win64::Agent::DiskThroughputCollector::read_counts()
{
    // Disk numbers may have gaps, so all of these are tried.
    constexpr uint32_t N_MAX_DISKS = 16;

    TransferCountMap result;

    for (uint32_t n_disk = 0; n_disk < N_MAX_DISKS; n_disk++)
    {
        const std::wstring path = L"\\\\.\\PhysicalDrive" +
                                  std::to_wstring(n_disk);

        // No access rights are asked for, so none beyond an ordinary user's are needed.
        const HANDLE disk = ::CreateFileW(path.c_str(),
                                          0,
                                          FILE_SHARE_READ | FILE_SHARE_WRITE,
                                          nullptr,
                                          OPEN_EXISTING,
                                          0,
                                          nullptr);

        if (disk != INVALID_HANDLE_VALUE)
        {
            DWORD            n_returned  = 0;
            DISK_PERFORMANCE performance = {};

            const BOOL is_read = ::DeviceIoControl(disk,
                                                   IOCTL_DISK_PERFORMANCE,
                                                   nullptr,
                                                   0,
                                                   &performance,
                                                   sizeof(performance),
                                                   &n_returned,
                                                   nullptr);

            if (is_read)
            {
                result[n_disk] = {static_cast<uint64_t>(performance.BytesRead.QuadPart),
                                  static_cast<uint64_t>(performance.BytesWritten.QuadPart)};
            }

            ::CloseHandle(disk);
        }
    }

    return result;
}
