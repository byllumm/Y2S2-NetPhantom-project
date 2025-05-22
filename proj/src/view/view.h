#ifndef _VIEW_H_
#define _VIEW_H_

#include <lcom/lcf.h>
#include "../io_devices/videocard/graphics.h"
#include "sprite.h"
#include "../game_state/game_state.h"
#include "../xpm/mouse.xpm"
#include "colors.h"

extern Sprite *mouse_sprite;

void setup_view();
void teardown_view(); 

void draw_mouse();

void clear_screen(uint32_t color);
int draw_sprite(Sprite *sprite, int x, int y);
void draw_frame();


#endif
