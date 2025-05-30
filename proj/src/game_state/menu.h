/**
 * @file menu.h
 * @brief Módulo responsável pela interface do menu do jogo. Inclui o menu principal, tela de vitória e de derrota.
 */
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

/// Sprite do cabeçalho (título ou mensagem final)
extern Sprite *header_sprite;
/// Sprite do primeiro botão (estado normal)
extern Sprite *first_button_normal_sprite;
/// Sprite do segundo botão (estado normal)
extern Sprite *second_button_normal_sprite;
/// Sprite do primeiro botão (estado ativo - hover)
extern Sprite *first_button_active_sprite;
/// Sprite do segundo botão (estado ativo - hover)
extern Sprite *second_button_active_sprite;

/// Tempo final registado (usado nos estados de vitória ou derrota)
extern rtc_time_t end_time;
/// Indica se o tempo final foi definido
extern bool end_time_set;


/**
 * @brief Inicializa os sprites usados no menu. Carrega os sprites necessários para os diferentes estados do menu (título, botões, mensagens de fim de jogo.
 */
void setup_menu();

/**
 * @brief Liberta memória usada pelos sprites usados no menu.
 */
void teardown_menu();

/**
 * @brief Atualiza os sprites visíveis com base no estado atual do jogo. Define que sprites devem ser mostrados no menu, consoante se está no menu principal,
 * vitória ou derrota.
 */
void update_menu_layout();

/**
 * @brief Verifica se o cursor do rato está sobre um botão.
 * @param btn_x Coordenada X do canto superior esquerdo do botão.
 * @param btn_y Coordenada Y do canto superior esquerdo do botão.
 * @param sprite Sprite do botão.
 * @return `true` se o rato estiver sobre o botão, `false` caso contrário.
 */
bool is_mouse_over_buttons(int btn_x, int btn_y, Sprite* sprite);

/**
 * @brief Atualiza o estado do jogo com base em cliques do rato sobre os botões do menu. Se o rato clicar num botão, esta função altera o estado do jogo de acordo com o botão clicado.
 */
void update_menu_mouse();

/**
 * @brief Desenha o menu no ecrã. Representa graficamente o cabeçalho e os botões apropriados ao estado atual. Também mostra a data e hora do fim do jogo nos estados de vitória ou derrota, caso aplicável.
 */
void draw_menu();

#endif
