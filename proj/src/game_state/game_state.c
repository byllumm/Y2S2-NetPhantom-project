#include "game_state.h"

void update_timer() {
  timer_int_handler();

  if(timer_counter % 60 == 0) {

    if(current_state == STATE_GAME) {
      remaining_time--;
      draw_timer(remaining_time);
      draw_frame();
    }
  }

  if(timer_counter % (60 * 3) == 0) {

    if(current_state == STATE_GAME) {
      security_level++;
      draw_security_bar(security_level);
      draw_frame();
    }
  }
}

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
      handle_node_click(network_nodes, NODE_COUNT);
      clear_screen(DARK_GREY);
      draw_network_map();
      draw_timer(remaining_time);
      draw_security_bar(security_level);
      draw_terminal();
    }

    draw_mouse();
    draw_frame();
    byte_index = 0;
  }
}
