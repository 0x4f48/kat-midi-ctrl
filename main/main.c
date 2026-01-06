#include <freertos/FreeRTOS.h>
#include <esp_http_server.h>
#include <freertos/task.h>
#include <esp_ota_ops.h>
#include <esp_system.h>
#include <nvs_flash.h>
#include <sys/param.h>
#include <esp_wifi.h>
#include <driver/gpio.h>
#include <esp_log.h>

#include "common.h"
#include "wifi-ota.h"
#include "midi.h"
#include "battery-monitor.h"
#include "led.h"

#define MAIN_TAG "MAIN"

//
// state managements
//
#define STATE_IDLE		0
#define STATE_PRESSING	1
#define STATE_PRESSED	2
#define STATE_RELEASING	3
#define STATE_RELEASED	4


#define BUTTON_CHECK_DELAY_MS 20
#define BUTTON_DEBOUNCE_COUNT 6


//
// static variables
//
static int buttons[NUM_CHANNELS] = {BUTTON1_GPIO, BUTTON2_GPIO, BUTTON3_GPIO, BUTTON4_GPIO};
//static int channel_leds[NUM_CHANNELS] = {LED1_GPIO, LED2_GPIO, LED3_GPIO, LED4_GPIO};
//static int mode_led[NUM_MODES] = { LED_BANK_A_GPIO, LED_BANK_B_GPIO, LED_EFFECT_GPIO};

static int press_counters[NUM_CHANNELS] = {0, 0, 0, 0};
static int state = STATE_IDLE;

// bank A/B and effect mode
static int current_mode = MODE_BANK_A;

void button_init() {
	// Configure the GPIO pin
    //gpio_reset_pin(BLINK_GPIO);
	//gpio_set_direction(BLINK_GPIO, GPIO_MODE_OUTPUT);

	// setup for channel leds and buttons
	for (int i = 0; i < NUM_CHANNELS; i++) {
		gpio_reset_pin(buttons[i]);
		gpio_set_direction(buttons[i], GPIO_MODE_INPUT);
		gpio_set_pull_mode(buttons[i], GPIO_PULLUP_ONLY);
	}
}

void start_wifi_ota_mode() {
	ESP_LOGI(MAIN_TAG, "Starting WiFi OTA mode...");

	// Create the WiFi OTA task
    xTaskCreatePinnedToCore(
        wifi_ota_task,      /* Function to implement the task */
        "OTA",        /* Name of the task */
        OTA_TASK_STACK_SIZE,     /* Stack size in bytes */
        NULL,           /* Parameter to pass */
        1,              /* Task priority */
        NULL,           /* Task handle */
        1);             /* Core 1 */
}


int check_buttons() {
	int active = 0;
	int val = GPIO_HI;
	for(int i = 0; i < NUM_CHANNELS; i++) {
		val = gpio_get_level(buttons[i]);
		if (val == GPIO_LO) {
			press_counters[i]++;
			// prevent overflow
			press_counters[i] = press_counters[i] > BUTTON_DEBOUNCE_COUNT ? BUTTON_DEBOUNCE_COUNT : press_counters[i];
			active++;
		}
	}
	return active;
}

void reset_button_counters() {
	for(int i = 0; i < NUM_CHANNELS; i++) {
		press_counters[i] = 0;
	}
}

void handle_button_press(int active_count) {
	// handling of button press events
	if (active_count == 1) {
		// for now, just toggle the corresponding LEDs
		for(int i = 0; i < NUM_CHANNELS; i++) {
			if (current_mode == MODE_EFFECT) {
				if (press_counters[i] >= BUTTON_DEBOUNCE_COUNT) {
					led_toggle_channel(i);
					if (led_get_channel(i) == GPIO_HI) {
						midi_send_message(current_mode, i, MIDI_EFFECT_ON);
					} else {
						midi_send_message(current_mode, i, MIDI_EFFECT_OFF);
					}
					break;
				}
			} else {
				// bank A or B mode
				if (press_counters[i] >= BUTTON_DEBOUNCE_COUNT) {
					led_switch_channel(i);
					midi_send_message(current_mode, i, 0);
					break;
				}
			}
		}
	} else if (active_count == 2) {

		//int data1 = 0;
		//int data2 = 0;

		if ((press_counters[0] >= BUTTON_DEBOUNCE_COUNT) &&
			(press_counters[1] >= BUTTON_DEBOUNCE_COUNT)) {
			// button 1 and 2, turn on mode led BANK_A and other to be off
			current_mode = MODE_BANK_A;
			led_switch_mode(current_mode);
			// set channel 1 (index 0)
			led_switch_channel(CHANNEL_1);
			midi_send_message(current_mode, CHANNEL_1, 0);

		} else if ((press_counters[1] >= BUTTON_DEBOUNCE_COUNT) &&
				   (press_counters[2] >= BUTTON_DEBOUNCE_COUNT)) {
			// button 2 and 3
			current_mode = MODE_EFFECT;

			led_switch_mode(current_mode);

			midi_send_message(current_mode, 0, MIDI_EFFECT_OFF);
			midi_send_message(current_mode, 1, MIDI_EFFECT_OFF);
			midi_send_message(current_mode, 2, MIDI_EFFECT_OFF);
			midi_send_message(current_mode, 3, MIDI_EFFECT_OFF);
		} else if ((press_counters[2] >= BUTTON_DEBOUNCE_COUNT) &&
			       (press_counters[3] >= BUTTON_DEBOUNCE_COUNT)) {
			// button 3 and 4
			current_mode = MODE_BANK_B;
			led_switch_mode(current_mode);
			// set channel 1 (index 0)
			led_switch_channel(CHANNEL_1);
			midi_send_message(current_mode, CHANNEL_1, 0);
		}
	}
}

void app_main(void) {

	// init gpios and midi interface
	button_init();
	led_init();
	midi_init();

	// check to see if button 4 is lowered at boot - if so, enter ota mode
	int button4_state = gpio_get_level(BUTTON4_GPIO);
	if (button4_state == 0) {
		ESP_LOGI(MAIN_TAG, "Button 4 held at boot - entering OTA mode");
		start_wifi_ota_mode();
		while((1)) {
			vTaskDelay(pdMS_TO_TICKS(1000));
		}
	}

	// create a message queue for the midi task
	QueueHandle_t midi_queue = xQueueCreate(10, sizeof(uint8_t[4]));
	if (midi_queue == NULL) {
		// Handle error: queue was not created
		ESP_LOGE(MAIN_TAG, "Failed to create MIDI queue");
	}


#if 1
	// Create a battery monitor task
	xTaskCreatePinnedToCore(
	    battery_monitor_task,      /* Function to implement the task */
	    "BATTERY_MONITOR",         /* Name of the task */
	    BATTERY_TASK_STACK_SIZE,     		/* Stack size in bytes */
	    NULL, /* Parameter to pass */
	    1,              /* Task priority */
	    NULL,           /* Task handle */
	    0);             /* Core 1 */
#endif

	// set default mode to bank A channel 1
	current_mode = MODE_BANK_A;
	led_switch_mode(current_mode);
	led_switch_channel(CHANNEL_1);
	midi_send_message(current_mode, CHANNEL_1, 0);

	while(1) {

		switch(state) {
			case STATE_IDLE: {
				int active_buttons = check_buttons(press_counters);
				if (active_buttons > 0) {
					state = STATE_PRESSING;
					ESP_LOGI(MAIN_TAG, "State change: IDLE -> PRESSING");
				}
				break;
			}
			case STATE_PRESSING: {
				int active_buttons = check_buttons(press_counters);
				if (active_buttons == 0) {
					state = STATE_IDLE;
					reset_button_counters();
					ESP_LOGI(MAIN_TAG, "State change: PRESSING -> IDLE");
				} else if (active_buttons == 1) {
					// only one button is pressing
					if (press_counters[0] >= BUTTON_DEBOUNCE_COUNT ||
						press_counters[1] >= BUTTON_DEBOUNCE_COUNT ||
						press_counters[2] >= BUTTON_DEBOUNCE_COUNT ||
						press_counters[3] >= BUTTON_DEBOUNCE_COUNT) {
							state = STATE_PRESSED;
							handle_button_press(1);
							ESP_LOGI(MAIN_TAG, "State change: PRESSING -> PRESSED");
					}
				} else if (active_buttons == 2) {
					// two buttons pressing, wait until both are debounced
					if ((press_counters[0] >= BUTTON_DEBOUNCE_COUNT ? 1 : 0) +
						(press_counters[1] >= BUTTON_DEBOUNCE_COUNT ? 1 : 0) +
						(press_counters[2] >= BUTTON_DEBOUNCE_COUNT ? 1 : 0) +
						(press_counters[3] >= BUTTON_DEBOUNCE_COUNT ? 1 : 0) == 2) {
							state = STATE_PRESSED;
							handle_button_press(2);
							ESP_LOGI(MAIN_TAG, "State change: PRESSING -> PRESSED");
						}
				} else {
					// more than two buttons pressing - ignore
					state = STATE_IDLE;
					reset_button_counters();
					ESP_LOGI(MAIN_TAG, "State change: PRESSING -> IDLE (too many buttons)");
				}
				break;
			}
			case STATE_PRESSED: {
				int active_buttons = check_buttons(press_counters);
				if (active_buttons == 0) {
					state = STATE_RELEASED;
					ESP_LOGI(MAIN_TAG, "State change: PRESSED -> RELEASING");
				}
				break;
			}
			/*
			case STATE_RELEASING: {
				int active_buttons = check_buttons(press_counters);
				if (active_buttons == 0) {
					state = STATE_RELEASED;
					ESP_LOGI(MAIN_TAG, "State change: RELEASING -> RELEASED");
				} else {
					state = STATE_PRESSED;
					ESP_LOGI(MAIN_TAG, "State change: RELEASING -> PRESSED");
				}
				break;
			}*/
			case STATE_RELEASED: {
				state = STATE_IDLE;
				reset_button_counters();
				ESP_LOGI(MAIN_TAG, "State change: RELEASED -> IDLE");
				break;
			}
		}



		vTaskDelay(pdMS_TO_TICKS(BUTTON_CHECK_DELAY_MS));
    }
}
