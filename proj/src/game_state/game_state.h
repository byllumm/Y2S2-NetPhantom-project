#ifndef _GAME_STATE_H_
#define _GAME_STATE_H_

#include "../io_devices/keyboard_mouse/mouse.h"
#include "../io_devices/timer/timer.h"
#include "../io_devices/keyboard_mouse/keyboard.h"
#include "../view/view.h"
#include "node.h"
#include "menu.h"
#include "game.h"

typedef struct {
  int timer;
  int keyboard;
  int mouse;
  int rtc;
} IrqSet;

typedef enum {
  STATE_MENU,
  STATE_GAME,
  STATE_GAME_WIN,
  STATE_GAME_LOSE,
  STATE_EXIT
} GameState;

extern GameState current_state;
extern uint16_t remaining_time;
extern uint16_t security_level;

void update_timer();
void update_keyboard();
void update_mouse();

#endif
