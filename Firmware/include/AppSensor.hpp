#pragma once

#include "ina219.h"

namespace app
{
    class AppSensor
    {
    private:
        ina219_t Sensor;

    public:
        void init(
            gpio_num_t sda = GPIO_NUM_16,
            gpio_num_t scl = GPIO_NUM_17
        )
        {
            ina219_init_desc(
                &Sensor,
                0x40,
                I2C_NUM_0,
                sda,
                scl
            );

            ina219_init(
                &Sensor
            );

            
        }
    };
}