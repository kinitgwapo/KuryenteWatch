#pragma once

#include "ina219.h"

namespace app
{
    class AppSensor
    {
    private:
        ina219_t Sensor = {};
        
        float bus_voltage = 0.0f;
        float shunt_voltage = 0.0f;
        float current = 0.0f;
        float power = 0.0f;

        static void ina219_Task(void *pvParameters);

    public:
        void init(gpio_num_t sda = GPIO_NUM_16, gpio_num_t scl = GPIO_NUM_17);

        void start(void);
    };
}