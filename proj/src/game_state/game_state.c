#include "game_state.h"



void process_mouse() {
  mouse_ih();
  mouse_sync_bytes();

  if(byte_index == 3) {
    mouse_sync_info();

    if(current_state == STATE_MENU) {
      update_menu_mouse();
      draw_menu();
    }
    byte_index = 0;
  }
}
