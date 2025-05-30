#ifndef _VIEW_H_
#define _VIEW_H_

#include <lcom/lcf.h>
#include "../io_devices/videocard/graphics.h"
#include "sprite.h"
#include "../game_state/game_state.h"
#include "../xpm/mouse.xpm"
#include "colors.h"

extern Sprite *mouse_sprite;

/**
 * 
 * @brief cria o sprite do rato
 * 
 */

void setup_view();

/**
 * 
 * @brief destroí o sprite do rato
 * 
 */


void teardown_view(); 

/**
 * 
 * @brief 
 * 
 */


void draw_mouse();

/**
 * 
 * @brief limpa o ecrã
 * @param color vai substituir os pixels do ecra "limpando-os"
 * 
 */


void clear_screen(uint32_t color);

/**
 * 
 * @brief 
 * @param sprite
 * @param x
 * @param y
 * @return 0 em caso de sucesso e 1 
 * 
 */


int draw_sprite(Sprite *sprite, int x, int y);

/**
 * 
 * @brief desenha o frame no ecra ao copiar o back buffer para o frame buffer
 * 
 */

void draw_frame();


#endif
