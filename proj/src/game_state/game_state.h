#ifndef _GAME_STATE_H_
#define _GAME_STATE_H_

#include "../io_devices/keyboard_mouse/mouse.h"
#include "../view/view.h"
#include "menu.h"

typedef struct {
  int timer;
  int keyboard;
  int mouse;
} IrqSet;

typedef enum {
  STATE_MENU,
  STATE_GAME,
  STATE_EXIT
} GameState;

extern GameState current_state;

void update_timer();
void update_keyboard();
void process_mouse();

void update_game_state();

#endif
