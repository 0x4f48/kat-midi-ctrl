#include <stdio.h>
//#include "freertos/FreeRTOS.h"
//#include "freertos/task.h"
#include "driver/uart.h"
#include "driver/gpio.h"
#include "sdkconfig.h"
#include "esp_log.h"

#include "common.h"
#include "midi.h"

#define EX_UART_NUM UART_NUM_2
#define TX_GPIO_NUM GPIO_NUM_17
#define RX_GPIO_NUM GPIO_NUM_16
#define BUF_SIZE (1024)


// MIDI channel 1 (0-15)
// CC command = (0xB0 | Channel (0-15)) + CC Number (0-127) + Value (0-127)
// PC command = (0xC0 | Channel (0-15)) + Program Number (0-127)
#define MIDI_CHANNEL        0
#define MIDI_CC_CMD         (0xB0 | MIDI_CHANNEL)
#define MIDI_PC_CMD         (0xC0 | MIDI_CHANNEL)

#define BANK_B_OFFSET       5
#define EFFECT_CC_OFFSET    16


void midi_init() {

    const uart_config_t uart_config = {
        .baud_rate = 31250,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };


    // Configure UART parameters
    ESP_ERROR_CHECK(uart_param_config(EX_UART_NUM, &uart_config));

    // Set UART pins (TX, RX, RTS, CTS)
    // The ESP32 allows flexible pin mapping via the GPIO matrix
    ESP_ERROR_CHECK(uart_set_pin(EX_UART_NUM, TX_GPIO_NUM, RX_GPIO_NUM, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));

    // Install UART driver using an event queue and a large buffer for reliable communication
    ESP_ERROR_CHECK(uart_driver_install(EX_UART_NUM, BUF_SIZE, 0, 0, NULL, 0));

}
//
// CC 16: BOOSTER SW
// CC 17: MOD SW
// CC 18: FX SW
// CC 19: DELAY SW
void midi_send_message(int mode, int data1, int data2) {
    // Construct MIDI message
    uint8_t message[3];
    size_t length = 3;
    switch(mode) {
        case MODE_BANK_A:
            message[0] = MIDI_PC_CMD;
            message[1] = data1 & 0x7F; // Program number
            length = 2;
            break;
        case MODE_BANK_B:
            message[0] = MIDI_PC_CMD;
            message[1] = (data1+BANK_B_OFFSET) & 0x7F; // Program number
            length = 2;
            break;
        case MODE_EFFECT:
            message[0] = MIDI_CC_CMD;
            message[1] = (data1+EFFECT_CC_OFFSET) & 0x7F; // Program number
            message[2] = data2 & 0x7F; // Value
            break;
    }
    // Send MIDI message over UART
    uart_write_bytes(EX_UART_NUM, (const char*)message, length);
}


#if 0
void midi_task(void *pvParameters) {

    init_midi_dev();
    printf("MIDI task\n ");

    QueueHandle_t midi_queue = *((QueueHandle_t*)pvParameters);


    // Example MIDI Note On message for middle C (note number 60) with velocity 100 on channel 1
    //const uint8_t note_on[] = {0x90, 60, 100};
    //const uint8_t note_off[] = {0x80, 60, 0};

    int ping = 0;

    while (1) {
        // Send Note On
        //send_midi_message(note_on, sizeof(note_on));
        //vTaskDelay(pdMS_TO_TICKS(500)); // Hold note for 500 ms

        // Send Note Off
        //send_midi_message(note_off, sizeof(note_off));
        //vTaskDelay(pdMS_TO_TICKS(500)); // Wait before next note
#if 0
        // wait for MIDI messages from the queue
        uint8_t midi_msg[3];
        if (xQueueReceive(midi_queue, midi_msg, portMAX_DELAY) == pdTRUE) {
            // send the received MIDI message
            send_midi_message(midi_msg, 3); // assuming 3-byte MIDI messages
        }
#else
        uint8_t test_ch2[2] = {0xC0, 0x01};
        uint8_t test_ch3[2] = {0xC0, 0x02};

        if (ping == 0) {
            send_midi_message(test_ch2, 2);
            ping = 1;
        } else {
            send_midi_message(test_ch3, 2);
            ping = 0;
        }
        vTaskDelay(pdMS_TO_TICKS(3000));

        //uint8_t test_msg[3] = {0x90, 60, 100}; // Note On, Middle C, Velocity 100
        //send_midi_message(test_msg, 3);
        //vTaskDelay(pdMS_TO_TICKS(1000));
#endif
    }
}
#endif