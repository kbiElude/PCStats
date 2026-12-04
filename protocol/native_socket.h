#pragma once

// The platform's socket API. For .cpp files only.
#ifdef _WIN32
    #ifndef NOMINMAX
        #define NOMINMAX
    #endif
    #ifndef WIN32_LEAN_AND_MEAN
        #define WIN32_LEAN_AND_MEAN
    #endif

    #include <winsock2.h>
    #include <ws2tcpip.h>
#else
    #include <errno.h>
    #include <lwip/sockets.h>
#endif

namespace PCStats::Protocol
{
#ifdef _WIN32
    typedef SOCKET    NativeSocket;
    typedef int       AddressLength;
#else
    typedef int       NativeSocket;
    typedef socklen_t AddressLength;
#endif
}
