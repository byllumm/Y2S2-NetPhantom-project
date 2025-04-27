#ifndef _KBD_H_
#define _KBD_H_

#include <lcom/lcf.h>
#include <stdint.h>

int keyboard_subscribe_int(uint8_t* bit_no);
int keyboard_unsubscribe_int();
void keyboard_ih();
int detect_esc_key();

#endif
