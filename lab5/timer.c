#include <lcom/lcf.h>
#include <lcom/timer.h>

#include <stdint.h>
#include "constants.h"

int timer_hook_id = 0;
int counter = 0;

int (timer_set_frequency)(uint8_t timer, uint32_t freq) {
  if(timer > 2){
    return 1;
  }

  uint8_t controlword;
  if(timer_get_conf(timer, &controlword) != OK){
    return 1;
  }

  uint16_t divisor = (uint16_t)(TIMER_FREQ / freq);

  uint8_t msb, lsb;

  if(util_get_LSB(divisor, &lsb) != OK || util_get_MSB(divisor, &msb) != OK){
    return 1;
  }

  uint8_t newcontrolword = (controlword & 0x0F) | TIMER_LSB_MSB;

  if(timer == 0){
    newcontrolword |= TIMER_SEL0;
  }
  else if(timer == 1){
    newcontrolword |= TIMER_SEL1;
  }
  else if(timer == 2){
    newcontrolword |= TIMER_SEL2;
  }
  else{
    return 1;
  }

  if(sys_outb(TIMER_CTRL, newcontrolword) != OK){
    return 1;
  }

  if(sys_outb(TIMER_0 + timer, lsb) != OK || sys_outb(TIMER_0 + timer, msb) != OK){
    return 1;
  }

  return 0;
}

int (timer_subscribe_int)(uint8_t *bit_no) {
  *bit_no = timer_hook_id;

  if(sys_irqsetpolicy(0, IRQ_REENABLE, &timer_hook_id) != OK){
    return 1;
  }

  return 0;
}

int (timer_unsubscribe_int)() {
  if(sys_irqrmpolicy(&timer_hook_id) != OK){
    return 1;
  }

  return 0;
}

void (timer_int_handler)() {
  counter++;
}

int (timer_get_conf)(uint8_t timer, uint8_t *st) {
  if(timer > 2 || st == NULL){
    return 1;
  }

  uint8_t readbackcommand = TIMER_RB_CMD | TIMER_RB_COUNT_ | TIMER_RB_SEL(timer);

  if(sys_outb(TIMER_CTRL, readbackcommand) != OK){
    return 1;
  }

  return util_sys_inb(TIMER_0 + timer, st);
}
