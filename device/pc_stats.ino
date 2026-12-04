#include <M5Unified.h>

// Paths are those of the assembled sketch, where the repository's source folders sit under src/.
#include "src/device/app/application.h"

namespace PCStats::Device
{
    static App::Application application;
}

void loop()
{
    // Short: the frame rate is limited by the windows.
    constexpr uint32_t LOOP_PAUSE_MS = 1;

    PCStats::Device::application.tick();
    delay                           (LOOP_PAUSE_MS);
}

void setup()
{
    constexpr uint32_t BAUD_RATE = 115200;

    auto config   = M5.config();
    bool is_ready = false;

    M5.begin    (config);
    Serial.begin(BAUD_RATE);

    is_ready = PCStats::Device::application.init();

    if (is_ready == false)
    {
        M5.Display.println("UI initialisation failed");
    }
}
