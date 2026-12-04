#include "utils.h"

#include <windows.h>

std::string PCStats::Win64::Agent::Utils::get_computer_name()
{
    constexpr DWORD N_MAX_CHARACTERS          = 256;
    constexpr DWORD N_MAX_UTF8_BYTES_PER_UNIT = 3;

    wchar_t     wide_name_array[N_MAX_CHARACTERS] = {};
    DWORD       n_characters                      = N_MAX_CHARACTERS;
    std::string result                            = "PC";

    const BOOL is_known = GetComputerNameW(wide_name_array,
                                           &n_characters);

    if (is_known)
    {
        char name_array[N_MAX_CHARACTERS * N_MAX_UTF8_BYTES_PER_UNIT] = {};

        const int n_bytes = WideCharToMultiByte(CP_UTF8,
                                                0,
                                                wide_name_array,
                                                static_cast<int>(n_characters),
                                                name_array,
                                                static_cast<int>(sizeof(name_array) ),
                                                nullptr,
                                                nullptr);

        if (n_bytes > 0)
        {
            result.assign(name_array,
                          static_cast<size_t>(n_bytes) );
        }
    }

    return result;
}

uint32_t PCStats::Win64::Agent::Utils::make_host_id(const std::string& in_name)
{
    // FNV-1a.
    constexpr uint32_t OFFSET_BASIS = 2166136261u;
    constexpr uint32_t PRIME        = 16777619u;

    uint32_t result = OFFSET_BASIS;

    for (const char character : in_name)
    {
        result = (result ^ static_cast<uint8_t>(character) ) * PRIME;
    }

    return (result != 0) ? result
                         : 1;
}
