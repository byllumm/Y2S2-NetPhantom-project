#include <lcom/lcf.h>
#include <lcom/timer.h>

#include <stdint.h>

#include "i8254.h"

int hook_id;
int counter = 0;

int(timer_set_frequency)(uint8_t timer, uint32_t freq) {

  if(freq < 19 || freq > TIMER_FREQ || timer > 2) {
    return 1;
  }

  uint8_t controlWord;
  if(timer_get_conf(timer, &controlWord) != OK) {
    return 1;
  }

  uint16_t divisor = (uint16_t)(TIMER_FREQ / freq);
  uint8_t newControlWord = (controlWord & 0x0F) | TIMER_LSB_MSB;
  uint8_t lsb, msb;

  if(util_get_LSB(divisor, &lsb) != OK || util_get_MSB(divisor, &msb) != OK) {
    return 1;
  }

  if(timer == 0) {
    newControlWord |= TIMER_SEL0;
  }
  else if(timer == 1) {
    newControlWord |= TIMER_SEL1;
  }
  else if(timer == 2) {
    newControlWord |= TIMER_SEL2;
  }
  else {
    return 1;
  }

  if(sys_outb(TIMER_CTRL, newControlWord) != OK) {
    return 1;
  }
  
  if(sys_outb(TIMER_0 + timer, lsb) != OK || sys_outb(TIMER_0 + timer, msb) != OK) {
    return 1;
  }

  return 0;
}

int (timer_subscribe_int)(uint8_t *bit_no) {
  hook_id = 0;

  *bit_no = hook_id;

  if(sys_irqsetpolicy(0, IRQ_REENABLE, &hook_id) != OK){
    return 1;
  }

  return 0;
}

int (timer_unsubscribe_int)() {
  if(sys_irqrmpolicy(&hook_id) != OK){
    return 1;
  }

  return 0;
}

void (timer_int_handler)() {
  counter++;
}

int timer_get_counter(){
  return counter;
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

int (timer_display_conf)(uint8_t timer, uint8_t st, enum timer_status_field field) {
  union timer_status_field_val conf_val;

  switch(field){
    case tsf_initial:
      switch ((st >> 4) & 0x03) {
        case 0:
          conf_val.in_mode = INVAL_val;
          break;

        case 1:
          conf_val.in_mode = LSB_only;
          break;

        case 2:
          conf_val.in_mode = MSB_only;
          break;

        case 3:
          conf_val.in_mode = MSB_after_LSB;
          break;
      }
      break;
    
    case tsf_mode:
      conf_val.count_mode = (st >> 1) & 0x07;
      break;
    
    case tsf_base:
      conf_val.bcd = (st & 0x01) ? true: false;
      break;

    case tsf_all:
      conf_val.byte = st;
      break;

  }

  if(timer_print_config(timer, field, conf_val) != OK){
    return 1;
  }

  return 0;
}
