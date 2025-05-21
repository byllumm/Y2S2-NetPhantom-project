#ifndef _MOUSE_H_
#define _MOUSE_H_

#include <lcom/lcf.h>
#include <stdint.h>
#include "i8042.h"
#include "KBC.h"
#include "../videocard/graphics.h"

typedef struct {
  uint8_t right_button;
  uint8_t left_button;
  int16_t x;
  int16_t y;
} MouseInfo;

extern MouseInfo mouse_info;
extern uint8_t byte_index;

int (mouse_subscribe_int)(uint8_t *bit_no);

int (mouse_unsubscribe_int)();

void (mouse_ih)();

void (mouse_sync_bytes)();

void (mouse_sync_info)();

int (mouse_write)(uint8_t command);

#endif
