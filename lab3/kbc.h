#ifndef _KBD_H_
#define _KBD_H_

#include <lcom/lcf.h>

int (kbd_subscribe_int)(uint8_t* bit_no);
int (kbd_unsubscribe_int)();

int (kbd_read_status)(uint8_t* status);
int (kbd_read_output_buffer)(uint8_t* data);
int (kbd_write_command)(uint8_t port, uint8_t command);
int (kbd_read_cmd_byte)(uint8_t* cmd_byte);
int (kbd_write_cmd_byte)(uint8_t cmd_byte);

#endif
