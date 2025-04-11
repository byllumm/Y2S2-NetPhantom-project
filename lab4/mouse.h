#ifndef _MOUSE_H_
#define _MOUSE_H_

#include <lcom/lcf.h>
#include "i8024.h"
#include "kbc.h"

int mouse_subscribe_int(uint8_t *bit_no);
int mouse_unsubscribe_int();
void (mouse_ih)();
void parse_packet(struct packet* p);
int mouse_cmd_write(uint8_t command);

#endif
