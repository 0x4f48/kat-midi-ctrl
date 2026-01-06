#ifndef __MIDI_H__
#define __MIDI_H__


#define MIDI_EFFECT_ON      127
#define MIDI_EFFECT_OFF     0

void midi_init();
void midi_send_message(int mode, int data1, int data2);

#endif /* __MIDI_H__ */
