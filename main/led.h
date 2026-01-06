#ifndef __LED_H__
#define __LED_H__

void led_init();
void led_switch_mode(int mode);
void led_switch_channel(int channel);
void led_toggle_channel(int channel);
int  led_get_channel(int channel);
void led_set_channel(int channel, int state);

#endif // __LED_H__
