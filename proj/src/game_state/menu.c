#include "menu.h"
#include "../io_devices/rtc/rtc.h"
#include "game.h"
#include "game_utils.h"

Sprite *header_sprite = NULL;
Sprite *first_button_normal_sprite = NULL;
Sprite *second_button_normal_sprite = NULL;
Sprite *first_button_active_sprite = NULL;
Sprite *second_button_active_sprite = NULL;

static Sprite *title_sprite = NULL;
static Sprite *game_over_sprite = NULL;
static Sprite *you_win_sprite = NULL;

static Sprite *play_button_normal_sprite = NULL;
static Sprite *exit_button_normal_sprite = NULL;
static Sprite *play_button_active_sprite = NULL;
static Sprite *exit_button_active_sprite = NULL;

static Sprite *retry_button_normal_sprite = NULL;
static Sprite *retry_button_active_sprite = NULL;
static Sprite *back_to_menu_button_normal_sprite = NULL;
static Sprite *back_to_menu_button_active_sprite = NULL;

static int first_btn_x, first_btn_y;
static int second_btn_x, second_btn_y;

static bool first_hovered = false;
static bool second_hovered = false;

rtc_time_t end_time;
bool end_time_set = false;

void setup_menu() {
  title_sprite = create_sprite((xpm_map_t) title_xpm);
  game_over_sprite = create_sprite((xpm_map_t) game_over_xpm);
  you_win_sprite = create_sprite((xpm_map_t) you_win_xpm);

  play_button_normal_sprite = create_sprite((xpm_map_t) play_button_normal_xpm);
  play_button_active_sprite = create_sprite((xpm_map_t) play_button_active_xpm);
  exit_button_normal_sprite = create_sprite((xpm_map_t) exit_button_normal_xpm);
  exit_button_active_sprite = create_sprite((xpm_map_t) exit_button_active_xpm);

  retry_button_normal_sprite = create_sprite((xpm_map_t) retry_button_normal_xpm);
  retry_button_active_sprite = create_sprite((xpm_map_t) retry_button_active_xpm);
  back_to_menu_button_normal_sprite = create_sprite((xpm_map_t) back_to_menu_button_normal_xpm);
  back_to_menu_button_active_sprite = create_sprite((xpm_map_t) back_to_menu_button_active_xpm);
}

void teardown_menu() {
  destroy_sprite(title_sprite);
  destroy_sprite(you_win_sprite);
  destroy_sprite(game_over_sprite);

  destroy_sprite(play_button_normal_sprite);
  destroy_sprite(play_button_active_sprite);
  destroy_sprite(exit_button_normal_sprite);
  destroy_sprite(exit_button_active_sprite);

  destroy_sprite(retry_button_normal_sprite);
  destroy_sprite(retry_button_active_sprite);
  destroy_sprite(back_to_menu_button_normal_sprite);
  destroy_sprite(back_to_menu_button_active_sprite);
}

void update_menu_layout() {

  if (current_state == STATE_MENU) {
    header_sprite = title_sprite;
    first_button_normal_sprite = play_button_normal_sprite;
    first_button_active_sprite = play_button_active_sprite;
    second_button_normal_sprite = exit_button_normal_sprite;
    second_button_active_sprite = exit_button_active_sprite;
  }

  else if (current_state == STATE_GAME_WIN || current_state == STATE_GAME_LOSE) {
    first_button_normal_sprite = retry_button_normal_sprite;
    first_button_active_sprite = retry_button_active_sprite;
    second_button_normal_sprite = back_to_menu_button_normal_sprite;
    second_button_active_sprite = back_to_menu_button_active_sprite;

    if (current_state == STATE_GAME_WIN) {
      header_sprite = you_win_sprite;
    }

    else {
      header_sprite = game_over_sprite;
    }
  }

  first_btn_x = (mode_info.XResolution - first_button_normal_sprite->width) / 2;
  first_btn_y = 300;

  second_btn_x = (mode_info.XResolution - second_button_normal_sprite->width) / 2;
  second_btn_y = 400;
}

bool is_mouse_over_buttons(int btn_x, int btn_y, Sprite *sprite) {
  return (mouse_info.x >= btn_x && mouse_info.x < btn_x + sprite->width) &&
         (mouse_info.y >= btn_y && mouse_info.y < btn_y + sprite->height);
}

void update_menu_mouse() {
  first_hovered = is_mouse_over_buttons(first_btn_x, first_btn_y, first_button_active_sprite);
  second_hovered = is_mouse_over_buttons(second_btn_x, second_btn_y, second_button_normal_sprite);

  if (mouse_info.left_button) {
    if (current_state == STATE_MENU) {
      if (first_hovered) {
        reset_game_state();
        current_state = STATE_GAME;
      }
      else if (second_hovered)
        current_state = STATE_EXIT;
    }

    else if (current_state == STATE_GAME_WIN || current_state == STATE_GAME_LOSE) {
      if (first_hovered) {
        reset_game_state();
        current_state = STATE_GAME;
      }
      else if (second_hovered)
        current_state = STATE_MENU;
    }
  }
}

void draw_menu() {
  clear_screen(0x222222);

  int header_x = (mode_info.XResolution - header_sprite->width) / 2;
  int header_y = 50;
  draw_sprite(header_sprite, header_x, header_y);

  Sprite *first_btn_sprite = first_hovered ? first_button_active_sprite : first_button_normal_sprite;
  int first_x = (mode_info.XResolution - first_btn_sprite->width) / 2;
  draw_sprite(first_btn_sprite, first_x, first_btn_y);

  Sprite *second_btn_sprite = second_hovered ? second_button_active_sprite : second_button_normal_sprite;
  int second_x = (mode_info.XResolution - second_btn_sprite->width) / 2;
  draw_sprite(second_btn_sprite, second_x, second_btn_y);

  if ((current_state == STATE_GAME_WIN || current_state == STATE_GAME_LOSE) && end_time_set) {
    rtc_time_t now = end_time;
    int x, y = 500, spacing = 2;
    const char *msg;

    if (current_state == STATE_GAME_WIN) {
      x = 65;
      msg = "hack successful at: ";
    }
    else {
      x = 150;
       msg = "caught at: ";
    }

    int msg_x = x, msg_y = y;

    for (int i = 0; msg[i] != '\0'; i++) {
      Sprite *letter_sprite = get_letter_sprite(msg[i]);
      if (!letter_sprite)
        letter_sprite = get_uppercase_letter_sprite(msg[i]);
      if (letter_sprite) {
        draw_sprite(letter_sprite, msg_x, msg_y);
        msg_x += letter_sprite->width + 1;
      }
    }

    int rtc_x = msg_x + 10;

    char digits[10] = {
      now.day / 10 + '0', now.day % 10 + '0',
      now.month / 10 + '0', now.month % 10 + '0',
      now.year / 10 + '0', now.year % 10 + '0',
      now.hours / 10 + '0', now.hours % 10 + '0',
      now.minutes / 10 + '0', now.minutes % 10 + '0'};

    // Draw DD
    draw_sprite(get_number_sprite(digits[0]), rtc_x, y);
    rtc_x += get_number_sprite(digits[0])->width + spacing;
    draw_sprite(get_number_sprite(digits[1]), rtc_x, y);
    rtc_x += get_number_sprite(digits[1])->width + spacing;

    // Draw '-'
    Sprite *dash = get_number_sprite('-');
    if (dash) {
      draw_sprite(dash, rtc_x, y);
      rtc_x += dash->width + spacing;
    }

    // Draw MM
    draw_sprite(get_number_sprite(digits[2]), rtc_x, y);
    rtc_x += get_number_sprite(digits[2])->width + spacing;
    draw_sprite(get_number_sprite(digits[3]), rtc_x, y);
    rtc_x += get_number_sprite(digits[3])->width + spacing;

    // Draw '-'
    if (dash) {
      draw_sprite(dash, rtc_x, y);
      rtc_x += dash->width + spacing;
    }

    // Draw YY
    draw_sprite(get_number_sprite(digits[4]), rtc_x, y);
    rtc_x += get_number_sprite(digits[4])->width + spacing;
    draw_sprite(get_number_sprite(digits[5]), rtc_x, y);
    rtc_x += get_number_sprite(digits[5])->width + spacing;

    // Space
    rtc_x += 10;
    draw_sprite(get_number_sprite(digits[6]), rtc_x, y);
    rtc_x += get_number_sprite(digits[6])->width + spacing;
    draw_sprite(get_number_sprite(digits[7]), rtc_x, y);
    rtc_x += get_number_sprite(digits[7])->width + spacing;

    // Draw ':'
    Sprite *colon = get_number_sprite(':');
    if (colon) {
      draw_sprite(colon, rtc_x, y);
      rtc_x += colon->width + spacing;
    }

    // Draw MM
    draw_sprite(get_number_sprite(digits[8]), rtc_x, y);
    rtc_x += get_number_sprite(digits[8])->width + spacing;
    draw_sprite(get_number_sprite(now.minutes % 10 + '0'), rtc_x, y);
    rtc_x += get_number_sprite(now.minutes % 10 + '0')->width + spacing;

    // Draw ':'
    if (colon) {
      draw_sprite(colon, rtc_x, y);
      rtc_x += colon->width + spacing;
    }

    // Draw SS
    draw_sprite(get_number_sprite(now.seconds / 10 + '0'), rtc_x, y);
    rtc_x += get_number_sprite(now.seconds / 10 + '0')->width + spacing;
    draw_sprite(get_number_sprite(now.seconds % 10 + '0'), rtc_x, y);
  }
}
