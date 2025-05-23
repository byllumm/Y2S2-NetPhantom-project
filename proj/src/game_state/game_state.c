#include "game_state.h"

void update_mouse() {
  mouse_ih();
  mouse_sync_bytes();

  if(byte_index == 3) {
    mouse_sync_info();

    if(current_state == STATE_MENU) {
      update_menu_mouse();
      draw_menu();
    }

    if(current_state == STATE_GAME) {
      clear_screen(DARK_GREY);
      draw_network_map();
      draw_timer(remaining_time);
      draw_security_bar(security_level);
    }

    draw_mouse();
    draw_frame();
    byte_index = 0;
  }
}
