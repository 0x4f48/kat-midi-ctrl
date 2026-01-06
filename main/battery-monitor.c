
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "sdkconfig.h"
#include "esp_log.h"
#include "esp_adc/adc_oneshot.h"

#include "battery-monitor.h"

#define ADC_PIN       ADC_CHANNEL_3     // Channel 3 - Check ESP32 Pinout for the GPIO Number
#define ADC_UNIT      ADC_UNIT_1        // ADC1
#define ADC_BITWIDTH  ADC_BITWIDTH_12   // 12-bit resolution (0-4095)
#define ADC_ATTEN     ADC_ATTEN_DB_12   // ~3.3V full-scale voltage


void (*low_battery_callback)(void) = NULL;

void register_low_battery_callback(void (*callback)(void)) {
    // Placeholder for registering a low battery callback
    // In a real implementation, you would store the callback and invoke it when needed
    ESP_LOGI("BATTERY_MONITOR", "Low battery callback registered.");
    low_battery_callback = callback;
}

void battery_monitor_task(void * pvParameters) {
    int adc_value;
    adc_oneshot_unit_handle_t adc_handle;

    // Initialize ADC Oneshot Mode Driver on the ADC Unit
    adc_oneshot_unit_init_cfg_t init_config = {
        .unit_id = ADC_UNIT,
        .clk_src = ADC_RTC_CLK_SRC_DEFAULT,
    };
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&init_config, &adc_handle));

    // Configure ADC channel
    adc_oneshot_chan_cfg_t config = {
        .bitwidth = ADC_BITWIDTH,
        .atten = ADC_ATTEN,
    };
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc_handle, ADC_PIN, &config));

    while (1) {
        // Placeholder for battery monitoring logic
        // e.g., read battery voltage, check thresholds, log status, etc.
        	// Read ADC value with Oneshot
        ESP_ERROR_CHECK(adc_oneshot_read(adc_handle, ADC_PIN, &adc_value));
        // Print ADC value
        ESP_LOGI("ADC Value", "%d", adc_value);
        // Delay 1 second


        if (low_battery_callback != NULL) {
            // Simulate low battery condition for demonstration purposes
            bool low_battery_detected = false; // Replace with actual condition
            if (low_battery_detected) {
                ESP_LOGW("BATTERY_MONITOR", "Low battery detected! Invoking callback.");
                low_battery_callback();
            }
        }


        // Wait for the next check interval
        vTaskDelay(pdMS_TO_TICKS(BATTERY_CHECK_INTERVAL_MS));
    }
}
