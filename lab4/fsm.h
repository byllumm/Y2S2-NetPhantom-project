#ifndef _FSM_H_
#define _FSM_H_

#include <stdint.h>

typedef enum {
  INIT,
  FIRST_LINE,
  VERTEX,
  SECOND_LINE,
  COMPLETE
} fsm_state_t;

typedef struct {
  fsm_state_t state;
  int16_t x_total;
  int16_t y_total;
} fsm_data_t;

void init_state_machine(fsm_data_t* fsm);
void update_state_machine(fsm_data_t* fsm, struct packet* p, uint8_t x_len, uint8_t tolerance);

#endif
