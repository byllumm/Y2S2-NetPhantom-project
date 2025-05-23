#ifndef _TIMER_H_
#define _TIMER_H_

#include <lcom/lcf.h>
#include <lcom/timer.h>
#include <stdint.h>
#include "i8254.h"

extern int timer_counter;

int (timer_subscribe_int)(uint8_t *bit_no);

int (timer_unsubscribe_int)();

void (timer_int_handler)();

int (timer_get_conf)(uint8_t timer, uint8_t *st);

int (timer_set_frequency)(uint8_t timer, uint32_t freq);

#endif
