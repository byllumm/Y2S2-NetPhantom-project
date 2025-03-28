#ifndef _KBD_H_
#define _KBD_H_

#include <lcom/lcf.h>

int (kbd_subscribe_int)(uint8_t* bit_no);
int (kbd_unsubscribe_int)();

void(kbc_polling_handler)();

#endif
