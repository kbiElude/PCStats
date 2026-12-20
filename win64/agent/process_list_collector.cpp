#include "process_list_collector.h"

#include <algorithm>

#include <windows.h>

#include <winternl.h>

#include "utils.h"

namespace PCStats::Win64::Agent
{
    // The start of what NtQuerySystemInformation() returns for each process; the public header hides most of it.
    struct ProcessEntry
    {
        ULONG          NextEntryOffset;
        ULONG          NumberOfThreads;
        LARGE_INTEGER  WorkingSetPrivateSize;
        ULONG          HardFaultCount;
        ULONG          NumberOfThreadsHighWatermark;
        ULONGLONG      CycleTime;
        LARGE_INTEGER  CreateTime;
        LARGE_INTEGER  UserTime;
        LARGE_INTEGER  KernelTime;
        UNICODE_STRING ImageName;
        LONG           BasePriority;
        HANDLE         UniqueProcessId;
    };
}

PCStats::Win64::Agent::ProcessListCollector::ProcessListCollector()
{
    m_previous_map  = read_processes();
    m_previous_time = std::chrono::steady_clock::now();
}

void PCStats::Win64::Agent::ProcessListCollector::append_descriptors(Protocol::StatDescriptorVec* inout_stat_vec_ptr) const
{
    inout_stat_vec_ptr->push_back({{"CPU %", "MB"}, static_cast<uint32_t>(StatId::PROCESSES), Protocol::StatKind::TABLE, 0.0f, "Processes", ""});
}

void PCStats::Win64::Agent::ProcessListCollector::collect(StatSampleVec* inout_sample_vec_ptr)
{
    // Windows counts processor time in units of 100 ns.
    constexpr double N_TIME_UNITS_PER_S = 1.0e7;
    constexpr double N_BYTES_PER_MB     = 1024.0 * 1024.0;
    constexpr double MAX_PERCENT        = 100.0;

    const ProcessReadingMap reading_map = read_processes();
    const TimePoint         now         = std::chrono::steady_clock::now();

    const double   elapsed_s      = std::chrono::duration<double>(now - m_previous_time).count();
    const uint32_t n_processors   = ::GetActiveProcessorCount(ALL_PROCESSOR_GROUPS);
    const double   available_time = elapsed_s * N_TIME_UNITS_PER_S * n_processors;

    if (reading_map.empty() == false &&
        available_time      >  0.0)
    {
        std::map<std::string, ProgramUsage> program_map;
        std::vector<ProgramUsage>           program_vec;
        Protocol::StatSample                sample;

        for (const auto& [process_id, reading] : reading_map)
        {
            const auto    previous = m_previous_map.find(process_id);
            ProgramUsage& program  = program_map[reading.name];

            program.memory_mb += static_cast<float>(static_cast<double>(reading.n_private_bytes) / N_BYTES_PER_MB);
            program.name       = reading.name;

            // The same id may since have gone to another process.
            if (previous                     != m_previous_map.end()    &&
                previous->second.create_time == reading.create_time     &&
                reading.processor_time       >= previous->second.processor_time)
            {
                const uint64_t used_time = reading.processor_time - previous->second.processor_time;

                program.cpu_percent += static_cast<float>(MAX_PERCENT * static_cast<double>(used_time) / available_time);
            }
        }

        for (const auto& [name, program] : program_map)
        {
            program_vec.push_back(program);
        }

        const auto is_busier_func = [](const ProgramUsage& in_first, const ProgramUsage& in_second)
        {
            return (in_first.cpu_percent != in_second.cpu_percent) ? in_first.cpu_percent > in_second.cpu_percent
                                                                   : in_first.memory_mb   > in_second.memory_mb;
        };

        std::sort(program_vec.begin(),
                  program_vec.end  (),
                  is_busier_func);

        program_vec.resize(std::min<size_t>(program_vec.size(), N_ROWS) );

        for (const ProgramUsage& program : program_vec)
        {
            sample.row_name_vec.push_back(program.name);
            sample.value_vec.push_back   (program.cpu_percent);
            sample.value_vec.push_back   (program.memory_mb);
        }

        sample.stat_id = static_cast<uint32_t>(StatId::PROCESSES);

        inout_sample_vec_ptr->push_back(sample);
    }

    m_previous_map  = reading_map;
    m_previous_time = now;
}

uint32_t PCStats::Win64::Agent::ProcessListCollector::get_min_interval_ms() const
{
    // Reading all processes is dear, and a list that reorders faster cannot be read.
    constexpr uint32_t INTERVAL_MS = 1000;

    return INTERVAL_MS;
}

PCStats::Win64::Agent::ProcessListCollector::ProcessReadingMap PCStats::Win64::Agent::ProcessListCollector::read_processes()
{
    // Room for the list to grow between two calls.
    constexpr uint32_t N_MAX_ATTEMPTS   = 4;
    constexpr ULONG    N_SPARE_BYTES    = 64 * 1024;
    constexpr NTSTATUS STATUS_TOO_SMALL = static_cast<NTSTATUS>(0xC0000004);

    uint32_t          n_attempts = 0;
    ULONG             n_needed   = 0;
    ProcessReadingMap result;
    NTSTATUS          status     = STATUS_TOO_SMALL;

    while (status     == STATUS_TOO_SMALL &&
           n_attempts <  N_MAX_ATTEMPTS)
    {
        if (n_needed + N_SPARE_BYTES > m_buffer_vec.size() )
        {
            m_buffer_vec.resize(n_needed + N_SPARE_BYTES);
        }

        status = ::NtQuerySystemInformation(SystemProcessInformation,
                                            m_buffer_vec.data(),
                                            static_cast<ULONG>(m_buffer_vec.size() ),
                                            &n_needed);

        n_attempts++;
    }

    if (status >= 0)
    {
        size_t offset    = 0;
        bool   has_entry = true;

        while (has_entry)
        {
            const ProcessEntry* entry_ptr  = reinterpret_cast<const ProcessEntry*>(m_buffer_vec.data() + offset);
            const uint64_t      process_id = reinterpret_cast<uintptr_t>(entry_ptr->UniqueProcessId);

            // Process zero stands for the idle processors.
            if (process_id                  != 0       &&
                entry_ptr->ImageName.Buffer != nullptr)
            {
                ProcessReading reading;

                reading.create_time     = static_cast<uint64_t>(entry_ptr->CreateTime.QuadPart);
                reading.n_private_bytes = static_cast<uint64_t>(entry_ptr->WorkingSetPrivateSize.QuadPart);
                reading.processor_time  = static_cast<uint64_t>(entry_ptr->KernelTime.QuadPart + entry_ptr->UserTime.QuadPart);

                reading.name = Utils::get_program_name(entry_ptr->ImageName.Buffer,
                                                       entry_ptr->ImageName.Length / sizeof(wchar_t) );

                result[process_id] = reading;
            }

            has_entry = (entry_ptr->NextEntryOffset != 0);
            offset   += entry_ptr->NextEntryOffset;
        }
    }

    return result;
}
