#include "game_state.h"

void process_mouse() {
  mouse_ih();
  mouse_sync_bytes();

  if(byte_index == 3) {
    mouse_sync_info();
    byte_index = 0;
  }
}

void update_game_state() {
  process_mouse();

  switch(current_state) {
    case STATE_MENU:
      update_menu_state();
      break;

    case STATE_GAME:
      break;

    case STATE_EXIT:
      break;
  }
}
