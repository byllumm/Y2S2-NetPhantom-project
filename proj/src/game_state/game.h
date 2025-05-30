#ifndef _GAME_H_
#define _GAME_H_

#include <lcom/lcf.h>
#include <stdint.h>
#include "../io_devices/videocard/graphics.h"
#include "../io_devices/keyboard_mouse/mouse.h"
#include "../view/colors.h"
#include "../view/sprite.h"
#include "../view/view.h"
#include "game_utils.h"
#include "node.h"
#include "security.h"

typedef enum {
  FEEDBACK_NONE,
  FEEDBACK_CORRECT,
  FEEDBACK_INCORRECT
} FeedbackStatus;

extern Node *current_node;
extern Node network_nodes[NODE_COUNT];
extern char command_buffer[46];
extern uint16_t command_len;

/**
 * @brief desenha uma bola que muda de cor dependendo se o jogador acerta ou erra um comando
 */

void draw_feedback_ball();

/**
 * @brief desenha os nodes do jogo
 * @param node pointer para o node que vai ser desenhado, se nao estiver selecionado nem tiver sido hackeado vai estar simplesmente com a circunferencia do node desenhada, se estiver
 * selecionado nesse momento ou já tiver sido hackeado vai estar completamente pintado
 */

void draw_node(Node *node);

/**
 * @brief desenha os caminhos entre os nodes
 */

void draw_network_map();
 /**
  * @brief desenha o tempo que falta até o jogador ficar sem tempo
  * @param time é o tempo que falta e vai ser displayed
  */

void draw_timer(int time);

/**
 * @brief escreve o texto junto da security da security bar
 */

void draw_security_label();

/**
 * @brief desenha a security bar com base no nível que o jogador está no momento, o nível que já atingiu fica a branco e o que ainda falta fica a cinzento
 * @param level é o nível no momento do jogador
 */

void draw_security_bar(int level);

/**
 * @brief desenha o terminal onde o jogador vê o comando esperado e o que está a escrever
 */

void draw_terminal();

/**
 * @brief devolve o comando que é esperado do jogador para conseguir hackear
 * @param type o tipo do nó se é uma firewall, router, database ou server
 * @return o tipo de node que é com > em antes ou uma string vazia se nao for um dos tipos descritos anteriormente
 */

const char* get_expected_command(NodeType type) ;

/**
 * @brief serve para verificar se todos os nós foram hackeados ou não
 * @return true se todos os nodes tiverem sido hackeados e false se pelo menos 1 nao tiver sido
 */
bool all_nodes_hacked();

/**
 * @brief serve para verificar se o rato está em cima do node
 * @param node pointer para o node que se quer verificar
 * @return true se o rato estiver em cima do node e false se não estiver
 */
bool is_mouse_over_node(Node *node);

/**
 * @brief lida com clicks do rato sobre nodes
 * @param nodes vetor com os nodes
 * @param num_nodes numero total de nodes
 */
void handle_node_click(Node *nodes, int num_nodes);

/**
 * @brief processa o comando introduzido pelo jogador
 * @param command é o comando introduzido pelo jogador
 */
void handle_command(const char *command);

/**
 * @brief reinicia o estado do jogo para o seu estado inicial
 */
void reset_game_state();

#endif
