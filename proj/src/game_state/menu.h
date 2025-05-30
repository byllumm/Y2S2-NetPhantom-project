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


/**
 * @brief cria os sprites usados no menu
 */

void setup_menu();

/**
 * 
 * @brief destrói os sprites usados no menu
 */

void teardown_menu();

/**
 * 
 * @brief atualiza o menu consoante o estado do jogo se é o STATE MENU mostra o título, o botão de jogar e o de sair, o STATE GAME WIN e o STATE GAME LOSE mostram o botão de tentar
 * novamente e o de voltar ao menu
 */

void update_menu_layout();

/**
 * 
 * @brief verifica se o rato está em cima de um botão
 * @param btn_x coordenada horizontal do canto superior esquerdo do botão
 * @param btn_y coordenada vertical do canto superior esquerdo do botão
 * @param sprite pointer para o sprite do botão
 * @return true se o rato está em cima dos botões e false se não estiver
 */

bool is_mouse_over_buttons(int btn_x, int btn_y, Sprite* sprite);

/**
 * 
 * @brief atualiza o STATE do menu se o rato clicar num botão
 */

void update_menu_mouse();

/**
 * @brief desenha dependendo do momento do jogo o STATE MENU, STATE GAME WIN e STATE GAME LOSE
 */

void draw_menu();

#endif
