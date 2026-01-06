#include <driver/gpio.h>

#include "common.h"
#include "led.h"

static int channel_led_ios[NUM_CHANNELS] = {LED1_GPIO, LED2_GPIO, LED3_GPIO, LED4_GPIO};
static int mode_led_ios[NUM_MODES] = { LED_BANK_A_GPIO, LED_BANK_B_GPIO, LED_EFFECT_GPIO};
static int channel_states[NUM_CHANNELS] = {GPIO_LO, GPIO_LO, GPIO_LO, GPIO_LO};

void led_init() {
// setup for channel leds and buttons
	for (int i = 0; i < NUM_CHANNELS; i++) {
		gpio_reset_pin(channel_led_ios[i]);
		gpio_set_direction(channel_led_ios[i], GPIO_MODE_OUTPUT);
	}

	for (int i = 0; i < NUM_MODES; i++) {
		gpio_reset_pin(mode_led_ios[i]);
		gpio_set_direction(mode_led_ios[i], GPIO_MODE_OUTPUT);
	}
}

void led_switch_mode(int mode) {
    // Turn off all mode LEDs
    gpio_set_level(LED_BANK_A_GPIO, GPIO_LO);
    gpio_set_level(LED_BANK_B_GPIO, GPIO_LO);
    gpio_set_level(LED_EFFECT_GPIO, GPIO_LO);

    // Turn on the selected mode LED
    switch(mode) {
        case MODE_BANK_A:
            gpio_set_level(LED_BANK_A_GPIO, GPIO_HI);
            break;
        case MODE_BANK_B:
            gpio_set_level(LED_BANK_B_GPIO, GPIO_HI);
            break;
        case MODE_EFFECT:
            gpio_set_level(LED_EFFECT_GPIO, GPIO_HI);
            // set all the channel leds off
            for (int i = 0; i < NUM_CHANNELS; i++) {
                channel_states[i] = GPIO_LO;
		        gpio_set_level(channel_led_ios[i], channel_states[i]);
        	}
            break;
        default:
            break;
    }
}

void led_switch_channel(int channel) {

    for(int i = 0; i < NUM_CHANNELS; i++) {
        if (i == channel) {
            channel_states[i] = GPIO_HI;
        } else {
            channel_states[i] = GPIO_LO;
        }
        gpio_set_level(channel_led_ios[i], channel_states[i]);
    }
}

void led_toggle_channel(int channel) {
    channel_states[channel] = channel_states[channel] ^ 1;
    gpio_set_level(channel_led_ios[channel], channel_states[channel]);
}

int led_get_channel(int channel) {
    return channel_states[channel];
}

void led_set_channel(int channel, int state) {
    channel_states[channel] = state;
    gpio_set_level(channel_led_ios[channel], channel_states[channel]);
}
