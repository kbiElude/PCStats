#include "utils.h"

#include <M5Unified.h>

void PCStats::Device::App::Utils::print_heartbeat()
{
    static uint32_t n_seconds = 0;

    Serial.printf("Hello from CoreS3 SE, up %lu s\n",
                  static_cast<unsigned long>(n_seconds) );

    n_seconds++;
}

void PCStats::Device::App::Utils::show_greeting()
{
    constexpr uint8_t TEXT_SIZE = 3;

    const int32_t center_x = M5.Display.width () / 2;
    const int32_t center_y = M5.Display.height() / 2;

    M5.Display.setTextDatum(middle_center);
    M5.Display.setTextSize (TEXT_SIZE);
    M5.Display.drawString  ("Hello, CoreS3 SE!",
                            center_x,
                            center_y);
}
