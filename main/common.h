#ifndef __COMMON_H__
#define __COMMON_H__

// Define the GPIO pin for the LED (GPIO 2 is common for onboard LEDs)
#define BLINK_GPIO 2

#define LED1_GPIO       5
#define LED2_GPIO       18
#define LED3_GPIO       19
#define LED4_GPIO       21

#define LED_BANK_A_GPIO 33
#define LED_BANK_B_GPIO 25
#define LED_EFFECT_GPIO 26

#define BUTTON1_GPIO    27
#define BUTTON2_GPIO    14
#define BUTTON3_GPIO    35
#define BUTTON4_GPIO    13

#define GPIO_LO 	    0
#define GPIO_HI		    1

#define NUM_CHANNELS    4
#define NUM_MODES  	    3

// modes
#define MODE_BANK_A	    0
#define MODE_BANK_B	    1
#define MODE_EFFECT	    2

#define CHANNEL_1       0
#define CHANNEL_2       1
#define CHANNEL_3       2
#define CHANNEL_4       3

#endif // __COMMON_H__