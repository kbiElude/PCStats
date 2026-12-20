#include "utils.h"

#include <cwchar>

#include <windows.h>

std::string PCStats::Win64::Agent::Utils::get_computer_name()
{
    constexpr DWORD N_MAX_CHARACTERS = 256;

    wchar_t     wide_name_array[N_MAX_CHARACTERS] = {};
    DWORD       n_characters                      = N_MAX_CHARACTERS;
    std::string result;

    const BOOL is_known = ::GetComputerNameW(wide_name_array,
                                             &n_characters);

    if (is_known)
    {
        result = to_utf8(wide_name_array,
                         n_characters);
    }

    return result.empty() ? "PC"
                          : result;
}

std::string PCStats::Win64::Agent::Utils::get_program_name(const wchar_t* in_file_name_ptr,
                                                           const size_t   in_n_characters)
{
    constexpr wchar_t EXTENSION[]            = L".exe";
    constexpr size_t  N_EXTENSION_CHARACTERS = 4;

    size_t n_characters = in_n_characters;

    if (n_characters > N_EXTENSION_CHARACTERS)
    {
        const wchar_t* ending_ptr = in_file_name_ptr + n_characters - N_EXTENSION_CHARACTERS;

        const bool has_extension = (_wcsnicmp(ending_ptr,
                                              EXTENSION,
                                              N_EXTENSION_CHARACTERS) == 0);

        if (has_extension)
        {
            n_characters -= N_EXTENSION_CHARACTERS;
        }
    }

    return to_utf8(in_file_name_ptr,
                   n_characters);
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

std::string PCStats::Win64::Agent::Utils::to_utf8(const wchar_t* in_text_ptr,
                                                  const size_t   in_n_characters)
{
    constexpr size_t N_MAX_BYTES_PER_UNIT = 3;

    std::string result(in_n_characters * N_MAX_BYTES_PER_UNIT,
                       '\0');
    int         n_bytes = 0;

    if (in_n_characters > 0)
    {
        n_bytes = ::WideCharToMultiByte(CP_UTF8,
                                        0,
                                        in_text_ptr,
                                        static_cast<int>(in_n_characters),
                                        result.data(),
                                        static_cast<int>(result.size() ),
                                        nullptr,
                                        nullptr);
    }

    result.resize(static_cast<size_t>(n_bytes) );

    return result;
}
