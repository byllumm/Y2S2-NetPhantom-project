/**
 * @file game_utils.h
 * @brief Header file com funções que serão executadas durante o modo ativo do jogo.
 */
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

/**
 * @brief Enumeração que representa o estado do feedback ao jogador perante o comando inserido.
 */
typedef enum {
  FEEDBACK_NONE,      /**< Sem feedback. */
  FEEDBACK_CORRECT,   /**< Comando correto. */
  FEEDBACK_INCORRECT  /**< Comando incorreto. */
} FeedbackStatus;

extern Node *current_node;              /**< Pointer para o nó atualmente selecionado. */
extern Node network_nodes[NODE_COUNT];  /**< Vetor com todos os nós da rede. */
extern char command_buffer[46];         /**< Buffer que armazena o comando atual inserido pelo jogador. */
extern uint16_t command_len;            /**< Comprimento atual do comando inserido. */

/**
 * @brief Desenha uma bola de feedback que muda de cor com base na correção do comando inserido. Verde para correto, vermelho para incorreto, cinzento para neutro.
 */
void draw_feedback_ball();

/**
 * @brief Desenha um nó da rede com base no seu estado.
 * @param node Ponteiro para o nó que será desenhado. Se estiver selecionado, preenchido com a cor correspondente ao seu tipo, se hackeado preenchido por uma cor verde; noutro caso, apenas o contorno será desenhado com a cor correspondente ao seu tipo.
 */
void draw_node(Node *node);

/**
 * @brief Desenha o mapa da rede, conectando os nós com linhas e desenhando cada nó individualmente.
 */
void draw_network_map();


/**
 * @brief Desenha o temporizador com o tempo restante para o jogador completar o objetivo.
 * @param time Tempo restante em segundos.
 */
void draw_timer(int time);

/**
 * @brief Desenha o rótulo "SECURITY-TRACE" e a dica do comando que permite baixar o nível de segurança.
 */
void draw_security_label();

/**
 * @brief Desenha a barra de segurança que representa o nível de alerta da rede.
 * @param level Nível atual de segurança (0 a MAX_SECURITY_LEVEL).
 */
void draw_security_bar(int level);

/**
 * @brief Desenha o terminal de comandos, que mostra o comando esperado e o que o jogador está a atualmente a escrever.
 */
void draw_terminal();

/**
 * @brief Obtém o comando esperado com base no tipo de nó.
 * @param type Tipo do nó (FIREWALL, ROUTER, DATABASE ou SERVER).
 * @return Comando esperado como string (prefixado com '>'), ou string vazia se o tipo for inválido.
 */
const char* get_expected_command(NodeType type) ;

/**
 * @brief Verifica se todos os nós foram hackeados.
 * @return true se todos os nós estiverem no estado NODE_HACKED; caso contrário, false.
 */
bool all_nodes_hacked();

/**
 * @brief Verifica se o cursor do rato está sobre um determinado nó.
 * @param node Pointer para o nó a ser verificado.
 * @return true se o rato estiver dentro do raio do nó; caso contrário, false.
 */
bool is_mouse_over_node(Node *node);

/**
 * @brief Processa o clique do rato sobre os nós da rede. Atualiza o nó selecionado com base na posição do cursor.
 * @param nodes Vetor com todos os nós da rede.
 * @param num_nodes Número total de nós no vetor.
 */
void handle_node_click(Node *nodes, int num_nodes);

/**
 * @brief Processa o comando inserido pelo jogador, atualizando o estado do nó selecionado se o comando estiver correto. Também reduz o nível de segurança caso o comando "reroute traffic" seja inserido.
 * @param command Comando inserido pelo jogador.
 */
void handle_command(const char *command);


/**
 * @brief Reinicia o estado do jogo, retornando todos os nós, tempo e nível de segurança ao estado original.
 */
void reset_game_state();

#endif
