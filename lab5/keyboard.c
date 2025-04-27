#include "keyboard.h"
#include "constants.h"
#include <lcom/lcf.h>
#include <stdint.h>

uint8_t scancode = 0;
int keyboard_hook_id = 1;

int keyboard_subscribe_int(uint8_t* bit_no){
  *bit_no = keyboard_hook_id;

  if(sys_irqsetpolicy(1, IRQ_REENABLE | IRQ_EXCLUSIVE, &keyboard_hook_id) != OK){
    printf("sys_irqsetpolicy() failed\n");
    return 1;
  }
  return 0;
}

int keyboard_unsubscribe_int() {
  if(sys_irqrmpolicy(&keyboard_hook_id) != OK) {
    printf("sys_irqrmpolicy() failed\n");
    return 1;
  }
  return 0;
}

void keyboard_ih() {
  uint8_t status;

  if(util_sys_inb(KBC_STATUS_REG, &status) != 0){
    return;
  }

  if(status & (KBC_STATUS_PARITY | KBC_STATUS_TIMEOUT)) {
    return;
  }

  if(status & KBC_STATUS_OUT_BUF) {
    if(util_sys_inb(KBC_OUT_BUF, &scancode) != 0){
      return;
    }
  }
}

int detect_esc_key() {
  uint8_t bit_no;
  int ipc_status, r;
  message msg;

  if(keyboard_subscribe_int(&bit_no) != 0){
    return 1;
  }

  int irq_set = BIT(bit_no);

  while(scancode != ESC_BREAK) {
    if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0){
      printf("driver_receive() failed with: %d", r);
      continue;
    }

    if(is_ipc_notify(ipc_status)) {
      switch(_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:
          if(msg.m_notify.interrupts & irq_set) {
            keyboard_ih();
          }
          break;

        default:
          break;
      }
    }
  }

  if(keyboard_unsubscribe_int() != 0){
    return 1;
  }

  return 0;
}
