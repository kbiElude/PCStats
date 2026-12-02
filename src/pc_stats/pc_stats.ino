#include <M5Unified.h>

namespace PCStats
{
    void print_heartbeat()
    {
        static uint32_t n_seconds = 0;

        Serial.printf("Hello from CoreS3 SE, up %lu s\n",
                      static_cast<unsigned long>(n_seconds) );

        n_seconds++;
    }

    void show_greeting()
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
}

void loop()
{
    constexpr uint32_t HEARTBEAT_PERIOD_MS = 1000;

    PCStats::print_heartbeat();
    delay                   (HEARTBEAT_PERIOD_MS);
}

void setup()
{
    constexpr uint32_t BAUD_RATE = 115200;

    auto config = M5.config();

    M5.begin    (config);
    Serial.begin(BAUD_RATE);

    PCStats::show_greeting();
}
