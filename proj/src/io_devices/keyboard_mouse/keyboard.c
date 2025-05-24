#include "keyboard.h"
#include "KBC.h"
#include "i8042.h"

int hook_id_keyboard = 1;
uint8_t scancode;

int (keyboard_subscribe_int)(uint8_t *bit_no) {
  if(bit_no == NULL) {
    return 1;
  }

  hook_id_keyboard = 1;
  *bit_no = hook_id_keyboard;

  if(sys_irqsetpolicy(KEYBOARD_IRQ, IRQ_REENABLE | IRQ_EXCLUSIVE, &hook_id_keyboard) != OK) {
    return 1;
  }

  return 0;
}

int (keyboard_unsubscribe_int)() {
  if(sys_irqrmpolicy(&hook_id_keyboard) != OK){
    return 1;
  }
  return 0;
}

void (kbc_ih)() {
  uint8_t status;

  if(util_sys_inb(KBC_STATUS_REG, &status) != 0){
    return;
  }

  if(status & (KBC_PARITY_ERR | KBC_TIMEOUT_ERR)){
    return;
  }

  if(status & KBC_FULL_OUT_BUF){
    if(util_sys_inb(KBC_OUT_BUF, &scancode) != 0){
      return;
    }

  }
}
