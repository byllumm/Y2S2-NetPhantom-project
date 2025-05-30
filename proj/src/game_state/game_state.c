#include "game_state.h"
#include "../io_devices/rtc/rtc.h"
#include "menu.h"

void update_timer() {
  timer_int_handler();

  if (timer_counter % 60 == 0) {

    if (current_state == STATE_GAME) {
      remaining_time--;
      draw_timer(remaining_time);
      draw_feedback_ball();
      draw_frame();
    }
  }

  if (timer_counter % (60 * 3) == 0) {

    if (current_state == STATE_GAME) {
      security_level++;
      draw_security_bar(security_level);
      draw_feedback_ball();

      if (security_level == MAX_SECURITY_LEVEL) {
        current_state = STATE_GAME_LOSE;
        rtc_read(&end_time);
        end_time_set = true;
        update_menu_layout();
        draw_menu();
      }
      
      if (remaining_time == 0) {
        current_state = STATE_GAME_LOSE;
        rtc_read(&end_time);
        end_time_set = true;
        update_menu_layout();
        draw_menu();
      }

      draw_frame();
    }
  }
}

void update_keyboard() {
  kbc_ih();

  if (current_state == STATE_GAME) {
    if (scancode < PRESS_CODE) {

      if (scancode == ENTER_PRESS) {
        handle_command(command_buffer);
        command_len = 0;
        command_buffer[0] = '\0';
      }

      else {
        char c = scancode_to_char(scancode);

        if (c && command_len < 45) {
          command_buffer[command_len++] = c;
          command_buffer[command_len] = '\0';
        }
      }
    }

    else if (scancode == BACKSPACE_RELEASE) {
      if (command_len > 0) {
        command_len--;
        command_buffer[command_len] = '\0';
      }
    }

    draw_network_map();
    draw_terminal();
    draw_feedback_ball();
    draw_mouse();
    draw_frame();
  }
}

void update_mouse() {
  mouse_ih();
  mouse_sync_bytes();

  if (byte_index == 3) {
    mouse_sync_info();
    
    if (current_state == STATE_MENU || current_state == STATE_GAME_WIN || current_state == STATE_GAME_LOSE) {
      update_menu_layout();
      update_menu_mouse();
      draw_menu();
    }
    
    else if (current_state == STATE_GAME) {
      handle_node_click(network_nodes, NODE_COUNT);
      clear_screen(DARK_GREY);
      draw_network_map();
      draw_timer(remaining_time);
      draw_security_bar(security_level);
      draw_feedback_ball();
      draw_terminal();
    }
    
    draw_mouse();
    draw_frame();
    byte_index = 0;
  }
}
