#include "esp_log.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "AppSensor.hpp"

#define INTERVAL 100

namespace app
{
    void AppSensor::init(gpio_num_t sda, gpio_num_t scl)
    {
        ESP_ERROR_CHECK(i2cdev_init());
        ESP_ERROR_CHECK(ina219_init_desc(&Sensor, 0x40, I2C_NUM_0, sda, scl));
        ESP_ERROR_CHECK(ina219_init(&Sensor));
        ESP_ERROR_CHECK(ina219_configure(&Sensor, INA219_BUS_RANGE_32V, INA219_GAIN_0_125, INA219_RES_12BIT_1S, INA219_RES_12BIT_1S, INA219_MODE_CONT_SHUNT_BUS));
        ESP_ERROR_CHECK(ina219_calibrate(&Sensor, 0.1f));
    }

    void AppSensor::ina219_Task(void *pvParameters)
    {
        AppSensor *self = static_cast<AppSensor *>(pvParameters);
        TickType_t time_ref = xTaskGetTickCount();

        while (true)
        {
            ESP_ERROR_CHECK(ina219_get_bus_voltage(&self->Sensor, &self->bus_voltage));
            ESP_ERROR_CHECK(ina219_get_shunt_voltage(&self->Sensor, &self->shunt_voltage));
            ESP_ERROR_CHECK(ina219_get_current(&self->Sensor, &self->current));
            ESP_ERROR_CHECK(ina219_get_power(&self->Sensor, &self->power));

            ESP_LOGI("AppSensor",
                    "VBUS: %.04f V, VSHUNT: %.04f mV, IBUS: %.04f mA, PBUS: %.04f mW",
                    self->bus_voltage,
                    self->shunt_voltage * 1000,
                    self->current * 1000,
                    self->power * 1000
            );
            
            xTaskDelayUntil(&time_ref, pdMS_TO_TICKS(INTERVAL));
        }
    }

    void AppSensor::start(void)
    {   
        BaseType_t err = xTaskCreate(ina219_Task, "sensor", 2048, this, 3, nullptr);
        if (err != pdPASS)
        {
            ESP_LOGE("AppSensor", "Failed to create INA219 task");
            abort();   
        }
    }
}