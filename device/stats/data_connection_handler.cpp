#include "data_connection_handler.h"

#include <chrono>

#ifdef ESP_PLATFORM
    #include <esp_pthread.h>
#endif

PCStats::Device::Stats::DataConnectionHandler::DataConnectionHandler(IDataConnection& in_connection,
                                                                     const ClockFunc& in_clock_func)
    :m_clock_func(in_clock_func),
     m_connection(in_connection)
{
}

PCStats::Device::Stats::DataConnectionHandler::~DataConnectionHandler()
{
    stop();
}

void PCStats::Device::Stats::DataConnectionHandler::configure_next_thread()
{
#ifdef ESP_PLATFORM
    constexpr int    CORE_WITHOUT_UI = 0;
    constexpr size_t N_STACK_BYTES   = 8192;

    esp_pthread_cfg_t config = esp_pthread_get_default_config();

    // The UI loop runs on the other core.
    config.pin_to_core = CORE_WITHOUT_UI;
    config.stack_size  = N_STACK_BYTES;
    config.thread_name = "connection";

    esp_pthread_set_cfg(&config);
#endif
}

void PCStats::Device::Stats::DataConnectionHandler::run()
{
    constexpr std::chrono::milliseconds PAUSE(5);

    while (m_is_stopping == false)
    {
        const uint32_t now_ms = m_clock_func();

        m_connection.tick          (now_ms);
        std::this_thread::sleep_for(PAUSE);
    }
}

void PCStats::Device::Stats::DataConnectionHandler::start()
{
    if (m_thread.joinable() == false)
    {
        m_is_stopping = false;

        configure_next_thread();

        m_thread = std::thread(&DataConnectionHandler::run,
                               this);
    }
}

void PCStats::Device::Stats::DataConnectionHandler::stop()
{
    if (m_thread.joinable() )
    {
        m_is_stopping = true;

        m_thread.join();
    }
}
