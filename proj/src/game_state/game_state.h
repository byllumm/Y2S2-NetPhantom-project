#ifndef _GAME_STATE_H_
#define _GAME_STATE_H_

#include "../io_devices/keyboard_mouse/mouse.h"
#include "../io_devices/timer/timer.h"
#include "../io_devices/keyboard_mouse/keyboard.h"
#include "../view/view.h"
#include "node.h"
#include "menu.h"
#include "game.h"

typedef struct {
  int timer;
  int keyboard;
  int mouse;
} IrqSet;

typedef enum {
  STATE_MENU,
  STATE_GAME,
  STATE_GAME_WIN,
  STATE_GAME_LOSE,
  STATE_EXIT
} GameState;

extern GameState current_state;
extern uint16_t remaining_time;
extern uint16_t security_level;

/**
 * atualiza o timer para atualizar o tempo restante(diminui), aumentar a barra de segurança e verificar se o tempo terminou ou a barra de segurança atingiu o máximo
 */
void update_timer();

/**
 * trata da o que vem do teclado enquanto o jogo está no STATE GAME ou seja só quando se está a jogar, interpreta a tecla que o jogador está a clicar e atualiza o comando no terminal
 */

void update_keyboard();

/**
 * atualiza a interface do jogo conforme o estado
 */

void update_mouse();

#endif
