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

void process_scancode() {
  static uint8_t scancode_bytes[2];
  static uint8_t scancode_size = 0;

  if(scancode == TWO_BYTE_CODE){
    scancode_bytes[0] = scancode;
    scancode_size = 1;
  }

  else {
    if(scancode_size == 1){
      scancode_bytes[1] = scancode;
      scancode_size = 2;
    }

    else{
      scancode_bytes[0] = scancode;
      scancode_size = 1;
    }

    bool is_make = !(scancode & 0x80);

    kbd_print_scancode(is_make, scancode_size, scancode_bytes);
    scancode_size = 0;
  }

}

void kbc_polling_handler(){
  uint8_t status;

  if(util_sys_inb(KBC_STATUS_REG, &status) != 0){
    return;
  }


  if((status & KBC_STATUS_OUT_BUF) && !(status & KBC_STATUS_AUX)){
    if(status & (KBC_STATUS_RECEIVE_TIMEOUT | KBC_STATUS_PARITY)){
      return;
    }

    if(util_sys_inb(KBC_OUT_BUF, &scancode) != 0){
      return;
    }

    process_scancode();
  }
}
