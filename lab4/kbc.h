#ifndef _KBC_H_
#define _KBC_H_

#include "i8024.h"
#include <lcom/lcf.h>

int read_kbc_status(uint8_t* status);
int read_kbc_output(uint8_t *output);
int write_kbc_command(uint8_t port, uint8_t command_byte);

#endif 
