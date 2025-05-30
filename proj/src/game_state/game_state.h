/**
 * @file game_state.h
 * @brief Header file com funções e definições para gestão dos estados de jogo e a sua relação com interrupções de dispositivos de entrada e saída
 */
#ifndef _GAME_STATE_H_
#define _GAME_STATE_H_

#include "../io_devices/keyboard_mouse/mouse.h"
#include "../io_devices/timer/timer.h"
#include "../io_devices/keyboard_mouse/keyboard.h"
#include "../view/view.h"
#include "node.h"
#include "menu.h"
#include "game.h"


/**
 * @struct IrqSet
 * @brief Estrutura que guarda os identificadores de interrupções.
 */
typedef struct {
  int timer;    /**< Identificador de interrupção do temporizador */
  int keyboard; /**< Identificador de interrupção do teclado */
  int mouse;    /**< Identificador de interrupção do rato */
} IrqSet;

typedef enum {
  STATE_MENU,       /**< Estado do menu principal */
  STATE_GAME,       /**< Estado ativo do jogo */
  STATE_GAME_WIN,   /**< Estado quando o jogador vence */
  STATE_GAME_LOSE,  /**< Estado quando o jogador perde */
  STATE_EXIT        /**< Estado de saída do jogo */
} GameState;

extern GameState current_state;     /**< Estado atual do jogo */
extern uint16_t remaining_time;     /**< Tempo restante do jogo */
extern uint16_t security_level;     /**< Nível de segurança atual */

/**
 * @brief Atualiza o temporizador do jogo.
 * 
 * @details Esta função decrementa o tempo restante a cada segundo,
 * aumenta o nível de segurança a cada 3 segundos e verifica se
 * o jogo deve terminar por tempo esgotado ou por segurança máxima.
 */
void update_timer();

/**
 * @brief Atualiza o jogo baseado na entrada do teclado.
 * 
 * @details Esta função interpreta os códigos de tecla recebidos durante o estado de jogo.
 * Permite escrever comandos, executá-los ao pressionar ENTER, e apagar texto com BACKSPACE.
 */
void update_keyboard();

/**
 * @brief Trata a entrada do rato consoante o estado do jogo.
 * 
 * @details Esta função processa os eventos do rato. No menu ou nos estados de vitória/derrota,
 * atualiza a navegação. Durante o jogo, lida com cliques nos network nodes e atualiza a interface.
 */
void update_mouse();

#endif
