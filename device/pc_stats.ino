#include <M5Unified.h>

// Paths are those of the assembled sketch, where the module folders sit under src/.
#include "src/mockup/mockup_browser.h"

namespace PCStats::Device
{
    static Mockup::MockupBrowser mockup_browser;
}

void loop()
{
    constexpr uint32_t LOOP_PAUSE_MS = 10;

    PCStats::Device::mockup_browser.tick();
    delay                              (LOOP_PAUSE_MS);
}

void setup()
{
    constexpr uint32_t BAUD_RATE = 115200;

    auto config   = M5.config();
    bool is_ready = false;

    M5.begin    (config);
    Serial.begin(BAUD_RATE);

    is_ready = PCStats::Device::mockup_browser.init();

    if (is_ready == false)
    {
        M5.Display.println("UI initialisation failed");
    }
}
