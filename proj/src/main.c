#include "game_state/game_state.h"
#include "game_state/menu.h"
#include "game_state/game.h"
#include "game_state/game_utils.h"
#include "view/view.h"
#include "view/colors.h"
#include "io_devices/timer/timer.h"
#include "io_devices/keyboard_mouse/keyboard.h"
#include "io_devices/keyboard_mouse/mouse.h"
#include "io_devices/videocard/graphics.h"

GameState current_state = STATE_MENU;
uint16_t remaining_time = 99;
uint16_t security_level = 0;

int (main)(int argc, char *argv[]) {
  lcf_set_language("EN-US");
  lcf_trace_calls("/home/lcom/labs/proj/debug/trace.txt");
  lcf_log_output("/home/lcom/labs/proj/debug/output.txt");
  if (lcf_start(argc, argv)) return 1;
  lcf_cleanup();
  return 0;
}

int setup(IrqSet *irqs) {
  uint8_t bit;

  if(set_frame_buffer(0x115) != 0) return 1;
  if(set_graphics_mode(0x115) != 0) return 1;

  if(timer_subscribe_int(&bit) != 0) return 1;
  irqs->timer = BIT(bit);

  if(keyboard_subscribe_int(&bit) != 0) return 1;
  irqs->keyboard = BIT(bit);

  if(mouse_subscribe_int(&bit) != 0) return 1;
  irqs->mouse = BIT(bit);

  if(mouse_write(ENABLE_STREAM_MODE) != 0) return 1;
  if(mouse_write(ENABLE_DATA_REPORT) != 0) return 1;

  return 0;
}

int tearDown() {
  if (vg_exit() != 0) return 1;

  if (timer_unsubscribe_int() != 0) return 1;
  if (keyboard_unsubscribe_int() != 0) return 1;
  if (mouse_unsubscribe_int() != 0) return 1;

  if(mouse_write(DISABLE_DATA_REPORT) != 0) return 1;

  return 0;
}


int (proj_main_loop)(int argc, char *argv[]) {
  IrqSet irqs;
  
  if(setup(&irqs) != 0) {
    tearDown();
    return 1;
  }

  setup_view();
  setup_menu();
  setup_numbers();
  setup_uppercase_letters();
  setup_letters();

  draw_menu();

  int ipc_status, r;
  message msg;

  while (current_state != STATE_EXIT) {
    
    if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
      printf("driver_receive failed with: %d", r);
      continue;
    }

    if (is_ipc_notify(ipc_status)) {
      switch(_ENDPOINT_P(msg.m_source)) {
        case HARDWARE: 

          if(msg.m_notify.interrupts & irqs.timer) {
            update_timer();
          }

          
          if (msg.m_notify.interrupts & irqs.mouse) {
            update_mouse();
          }

          if(msg.m_notify.interrupts & irqs.keyboard) {
            kbc_ih();

            if(current_state == STATE_GAME) {
              if(scancode < 0x80) {
                char c = scancode_to_char(scancode);

                if(c && command_len < 100) {
                  command_buffer[command_len++] = c;
                  command_buffer[command_len] = '\0';
                }

                draw_terminal();
                draw_frame();
              }
            }
          }
        }
    }
  }

  teardown_letters();
  teardown_uppercase_letters();
  teardown_numbers();
  teardown_menu();
  teardown_view();

  if(tearDown() != 0) return 1;

  return 0;
}
