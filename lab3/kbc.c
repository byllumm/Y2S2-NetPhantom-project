#include <lcom/lcf.h>

#include "kbc.h"
#include "i8254.h"

int kbd_hook_id = 1;
uint8_t scancode;

void(kbc_ih)(){
  uint8_t status;
  static uint8_t bytes[2];
  static uint8_t size = 1;
  static bool two_byte = false;

  if(util_sys_inb(KBC_STATUS_REG, &status) != 0){
    return;
  }

  if(status & (KBC_STATUS_PARITY | KBC_STATUS_RECEIVE_TIMEOUT)){
    return;
  }

  if(status & KBC_STATUS_OUT_BUF){
    if(util_sys_inb(KBC_OUT_BUF, &scancode) != 0){
      return;
    }

    if(scancode == TWO_BYTE_CODE){
      two_byte = true;
      bytes[0] = scancode;
      size = 2;
      return;
    }

    if(two_byte){
      bytes[1] = scancode;
      two_byte = false;
    }
    else {
      bytes[0] = scancode;
      size = 1;
    }
  }

  bool make = !(bytes[size - 1] & 0x80);

  kbd_print_scancode(make, size, bytes);
}

int (kbd_subscribe_int)(uint8_t* bit_no){
  *bit_no = kbd_hook_id;

  if(sys_irqsetpolicy(1, IRQ_REENABLE | IRQ_EXCLUSIVE, &kbd_hook_id) != OK){
    return 1;
  }
  return 0;
}

int (kbd_unsubscribe_int)(){
  if(sys_irqrmpolicy(&kbd_hook_id) != OK){
    return 1;
  }
  return 0;
}





int (kbd_read_status)(uint8_t* status) {

  if(util_sys_inb(KBC_STATUS_REG, status) != 0){
    return 1;
  }

  return 0;
}

int (kbd_read_output_buffer)(uint8_t* data){

  uint8_t status;

  if(kbd_read_status(&status) != 0){
    return 1;
  }

  if(status & (KBC_STATUS_PARITY | KBC_STATUS_RECEIVE_TIMEOUT)){
    return 1;
  }

  if(util_sys_inb(KBC_OUT_BUF, data) != 0){
    return 1;
  }

  return 0;
}

int (kbd_write_command)(uint8_t port, uint8_t command){
  uint8_t status;

  for(int i = 0; i < 5; i++){

    if(kbd_read_status(&status) != 0){
      return 1;
    }

    if((status & KBC_STATUS_IN_BUF) == 0){
      break;
    }

    tickdelay(micros_to_ticks(DELAY_US));

  }

  if(sys_outb(port, command) != OK){
    return 1;
  }

  return 0;
}

int (kbd_read_cmd_byte)(uint8_t* cmd_byte){
  if(kbd_write_command(KBC_STATUS_REG, READ_KBC_CMD_BYTE) != 0){
    return 1;
  }

  if(kbd_read_output_buffer(cmd_byte) != 0){
    return 1;
  }

  return 0;
}

int (kbd_write_cmd_byte)(uint8_t cmd_byte){
  if(kbd_write_command(KBC_CMD_REG, WRITE_KBC_CMD_BYTE) != 0){
    return 1;
  }

  if(kbd_write_command(KBC_CMD_ARG, cmd_byte) != 0){
    return 1;
  }

  return 0;
}
