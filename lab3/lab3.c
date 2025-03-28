#include <lcom/lcf.h>

#include <lcom/lab3.h>

#include <stdbool.h>
#include <stdint.h>

#include "kbc.h"
#include "i8254.h"

extern uint8_t scancode;
extern uint32_t sys_inb_count;
uint32_t elapsed_time = 0;

int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  // [comment this out if you don't want/need it]
  lcf_trace_calls("/home/lcom/labs/lab3/trace.txt");

  // enables to save the output of printf function calls on a file
  // [comment this out if you don't want/need it]
  lcf_log_output("/home/lcom/labs/lab3/output.txt");

  // handles control over to LCF
  // [LCF handles command line arguments and invokes the right function]
  if (lcf_start(argc, argv))
    return 1;

  // LCF clean up tasks
  // [must be the last statement before return]
  lcf_cleanup();

  return 0;
}

int(kbd_test_scan)() {
  uint8_t bit_no;
  int ipc_status, r;
  message msg;

  if(kbd_subscribe_int(&bit_no) != 0){
    return 1;
  }
  
  int irq_set = BIT(bit_no);
  
  while(scancode != ESC_BREAK) {

    if ( (r = driver_receive(ANY, &msg, &ipc_status)) != 0 ) { 
      printf("driver_receive failed with: %d", r);
      continue;
    }

    if (is_ipc_notify(ipc_status)) {
      switch (_ENDPOINT_P(msg.m_source)) {
          case HARDWARE: 			
            if (msg.m_notify.interrupts & irq_set) {
              kbc_ih();
            }
            break;
          default:
            break;
      }
    }

  }
  if(kbd_unsubscribe_int() != 0){
    return 1;
  }

  kbd_print_no_sysinb(sys_inb_count);
  return 0;
}

int(kbd_test_poll)() {
  bool running = true;

  while(running){
    kbc_polling_handler();

    if(scancode == ESC_BREAK){
      running = false;
    }

    tickdelay(micros_to_ticks(DELAY_US));
  }

  kbd_print_no_sysinb(sys_inb_count);

  uint8_t cmd_byte;
  uint8_t new_cmd_byte;

  if(sys_outb(KBC_STATUS_REG, READ_KBC_CMD_BYTE) != OK || util_sys_inb(KBC_OUT_BUF, &cmd_byte) != OK) {
    printf("Failed to read command byte!\n");
    return 1;
  }

  new_cmd_byte = cmd_byte;
  new_cmd_byte |= BIT(0);

  if(sys_outb(KBC_STATUS_REG, KBC_OUT_BUF) != OK || sys_outb(KBC_OUT_BUF, new_cmd_byte) != OK){
    printf("Failed to write command byte!\n");
    return 1;
  }

  return 0;
}

int(kbd_test_timed_scan)(uint8_t n) {
  int ipc_status, r;
  message msg;
  uint8_t keyboard_irq, timer_irq;

  if(kbd_subscribe_int(&keyboard_irq) != 0){
    return 1;
  }

  if(timer_subscribe_int(&timer_irq) != 0){
    kbd_unsubscribe_int();
    return 1;
  }

  int irq_keyboard_set = BIT(keyboard_irq);
  int irq_timer_set = BIT(timer_irq);

  bool exitloop = false;

  while(!exitloop){
    
    if((r = driver_receive(ANY, &msg, &ipc_status)) != 0){
      printf("driver_receive failed with: %d", r);
      continue;
    }

    if(is_ipc_notify(ipc_status)){
      switch (_ENDPOINT_P(msg.m_source)){
        case HARDWARE:

          if(msg.m_notify.interrupts & irq_keyboard_set){
            kbc_ih();

            if(scancode == ESC_BREAK){
              exitloop = true;
            }

            elapsed_time = 0;
          }

          if(msg.m_notify.interrupts & irq_timer_set){
            timer_int_handler();

            if(elapsed_time >= n * 60){
              exitloop = true;
            }
          }
          break;
        
        default:
          break;
      }
    }
  }

  if(kbd_unsubscribe_int() != 0){
    return 1;
  }

  if(timer_unsubscribe_int() != 0){
    return 1;
  }

  return 0;
}
