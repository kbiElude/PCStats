#include <M5Unified.h>

// Paths are those of the assembled sketch, where the module folders sit under src/.
#include "src/app/utils.h"

void loop()
{
    constexpr uint32_t HEARTBEAT_PERIOD_MS = 1000;

    PCStats::Device::App::Utils::print_heartbeat();
    delay                                       (HEARTBEAT_PERIOD_MS);
}

void setup()
{
    constexpr uint32_t BAUD_RATE = 115200;

    auto config = M5.config();

    M5.begin    (config);
    Serial.begin(BAUD_RATE);

    PCStats::Device::App::Utils::show_greeting();
}
