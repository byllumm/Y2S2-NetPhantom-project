#ifndef _MENU_H_
#define _MENU_H_

#include "../io_devices/rtc/rtc.h" 
#include "../io_devices/videocard/graphics.h"
#include "../io_devices/keyboard_mouse/mouse.h"
#include "../view/sprite.h"
#include "../view/view.h"
#include "../view/colors.h"
#include "../xpm/title.xpm"
#include "../xpm/game_over.xpm"
#include "../xpm/you_win.xpm"
#include "../xpm/buttons/play_button_normal.xpm"
#include "../xpm/buttons/play_button_active.xpm"
#include "../xpm/buttons/exit_button_normal.xpm"
#include "../xpm/buttons/exit_button_active.xpm"
#include "../xpm/buttons/retry_button_normal.xpm"
#include "../xpm/buttons/retry_button_active.xpm"
#include "../xpm/buttons/back_to_menu_button_normal.xpm"
#include "../xpm/buttons/back_to_menu_button_active.xpm"

extern Sprite *header_sprite;
extern Sprite *first_button_normal_sprite;
extern Sprite *second_button_normal_sprite;
extern Sprite *first_button_active_sprite;
extern Sprite *second_button_active_sprite;
extern rtc_time_t end_time;
extern bool end_time_set;

void setup_menu();
void teardown_menu();

void update_menu_layout();

bool is_mouse_over_buttons(int btn_x, int btn_y, Sprite* sprite);

void update_menu_mouse();

void draw_menu();

#endif
