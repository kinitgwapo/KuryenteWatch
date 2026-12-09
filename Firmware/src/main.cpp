#include "AppSensor.hpp"
#include "AppWiFi.hpp"

namespace
{
    app::AppSensor app_sensor;
    app::AppWiFi app_wifi;
}

extern "C" void app_main()
{
    app_sensor.init();
    app_sensor.start();

    app_wifi.init();
}