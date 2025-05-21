#include "menu.h"

Sprite *title_sprite = NULL;
Sprite *play_button_normal_sprite = NULL;
Sprite *play_button_active_sprite = NULL;
Sprite *exit_button_normal_sprite = NULL;
Sprite *exit_button_active_sprite = NULL;

static int play_btn_x, play_btn_y;
static int exit_btn_x, exit_btn_y;

static bool play_hovered = false;
static bool exit_hovered = false;

static bool prev_left_button_pressed = false;

void setup_menu() {
  title_sprite = create_sprite((xpm_map_t) title_xpm);
  play_button_normal_sprite = create_sprite((xpm_map_t) play_button_normal_xpm);
  play_button_active_sprite = create_sprite((xpm_map_t) play_button_active_xpm);
  exit_button_normal_sprite = create_sprite((xpm_map_t) exit_button_normal_xpm);
  exit_button_active_sprite = create_sprite((xpm_map_t) exit_button_active_xpm);

  play_btn_x = (mode_info.XResolution - play_button_normal_sprite->width) / 2;
  play_btn_y = 300;

  exit_btn_x = (mode_info.XResolution - exit_button_normal_sprite->width) / 2;
  exit_btn_y = 400;
}

void teardown_menu() {
  destroy_sprite(title_sprite);
  destroy_sprite(play_button_normal_sprite);
  destroy_sprite(play_button_active_sprite);
  destroy_sprite(exit_button_normal_sprite);
  destroy_sprite(exit_button_active_sprite);
}

bool is_mouse_over_buttons(int btn_x, int btn_y, Sprite *sprite) {
  return (mouse_info.x >= btn_x && mouse_info.x < btn_x + sprite->width) && 
         (mouse_info.y >= btn_y && mouse_info.y < btn_y + sprite->height);
}

void update_menu_state() {
  play_hovered = is_mouse_over_buttons(play_btn_x, play_btn_y, play_button_normal_sprite);
  exit_hovered = is_mouse_over_buttons(exit_btn_x, exit_btn_y, exit_button_normal_sprite);

  bool left_pressed = mouse_info.left_button != 0;
  if(left_pressed && !prev_left_button_pressed) {
    if(play_hovered) {
      current_state = STATE_GAME;
    }

    else if (exit_hovered) {
      current_state = STATE_EXIT;
    }
  }
  prev_left_button_pressed = left_pressed;
}

void draw_menu() {
  clear_screen(0x222222);

  int title_x = (mode_info.XResolution - title_sprite->width) / 2;
  int title_y = 50;
  draw_sprite(title_sprite, title_x, title_y);

  Sprite *play_sprite = play_hovered ? play_button_active_sprite : play_button_normal_sprite;
  int play_x = (mode_info.XResolution - play_sprite->width) / 2;
  draw_sprite(play_sprite, play_x, play_btn_y);

  Sprite *exit_sprite = exit_hovered ? exit_button_active_sprite : exit_button_normal_sprite;
  int exit_x = (mode_info.XResolution - exit_sprite->width) / 2;
  draw_sprite(exit_sprite, exit_x, exit_btn_y);
}
