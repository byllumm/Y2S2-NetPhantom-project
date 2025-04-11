#include <lcom/lcf.h>
#include "fsm.h"
#include <stdlib.h>

void init_state_machine(fsm_data_t* fsm){
  fsm->state = INIT;
  fsm->x_total = 0;
  fsm->y_total = 0;
}

void update_state_machine(fsm_data_t* fsm, struct packet* p, uint8_t x_len, uint8_t tolerance){
  bool left_pressed = p->lb && !p->rb && !p->mb;
  bool right_pressed = !p->lb && p->rb && !p->mb;
  bool nothing_pressed = !p->lb && !p->rb && !p->mb;

  switch(fsm->state) {
    case INIT:
      if(left_pressed){
        fsm->x_total = 0;
        fsm->y_total = 0;
        fsm->state = FIRST_LINE;
      }
      break;

    case FIRST_LINE:
      if(left_pressed) {
        if(p->delta_x < -tolerance || p->delta_y < -tolerance) {
          fsm->state = INIT;
          break;
        }

        fsm->x_total += p->delta_x;
        fsm->y_total += p->delta_y;
      }

      else if (nothing_pressed) {
        if(abs(fsm->x_total) >= x_len && abs(fsm->y_total) > abs(fsm->x_total)){
          fsm->state = VERTEX;
        }
        else {
          fsm->state = INIT;
        }
      }

      else {
        fsm->state = INIT;
      }

      break;

    case VERTEX:
      if(right_pressed){
        fsm->x_total = 0;
        fsm->y_total = 0;
        fsm->state = SECOND_LINE;
      }

      else if(abs(p->delta_x) > tolerance || abs(p->delta_y) > tolerance){
        fsm->state = INIT;
      }

      break;

    case SECOND_LINE:
      if(right_pressed){
        if(p->delta_x < -tolerance || p->delta_y < -tolerance){
          fsm->state = INIT;
          break;
        }

        fsm->x_total += p->delta_x;
        fsm->y_total += p->delta_y;
      }

      else if (nothing_pressed){
        if(abs(fsm->x_total) >= x_len && abs(fsm->y_total) > abs(fsm->x_total)) {
          fsm->state = COMPLETE;
        }

        else {
          fsm->state = INIT;
        }
      }

      else {
        fsm->state = INIT;
      }

      break;

    case COMPLETE:
      break;
  }
}
