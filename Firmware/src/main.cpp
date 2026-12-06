#include "AppSensor.hpp"

namespace
{
    app::AppSensor app_sensor;
}

extern "C" void app_main()
{
    app_sensor.init();
    app_sensor.start();
}