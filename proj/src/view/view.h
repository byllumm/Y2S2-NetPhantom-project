/**
 * @file view.h
 * @brief Header file com funções que serão ajudaram na execução de double_buffering e utilização de sprites comuns.
 */
#ifndef _VIEW_H_
#define _VIEW_H_

#include <lcom/lcf.h>
#include "../io_devices/videocard/graphics.h"
#include "sprite.h"
#include "../game_state/game_state.h"
#include "../xpm/mouse.xpm"
#include "colors.h"

// Sprite do rato
extern Sprite *mouse_sprite;

/**
 * @brief Inicializa a visualização, criando o sprite do rato. Deve ser chamado antes de desenhar o rato no ecrã.
 */
void setup_view();

/**
 * @brief Liberta os recursos associados ao sprite do rato. Deve ser chamado quando a visualização deixar de ser necessária, para evitar leaks de memória.
 */
void teardown_view(); 

/**
 * @brief Desenha o sprite do rato na posição atual. Usa as coordenadas armazenadas em `mouse_info` para posicionar o sprite.
 */
void draw_mouse();

/**
 * @brief Limpa o ecrã preenchendo-o com uma cor específica.
 * @param color Cor (em formato uint32_t) que substituirá todos os pixels do ecrã.
 */
void clear_screen(uint32_t color);

/**
 * @brief Desenha um sprite numa posição específica do ecrã. Ignora pixels com cor transparente (0x123456).
 * @param sprite Pointer para o sprite a ser desenhado.
 * @param x Coordenada horizontal onde o sprite será desenhado.
 * @param y Coordenada vertical onde o sprite será desenhado.
 * 
 * @return int 0 em caso de sucesso, 1 se houver erro ao desenhar algum pixel.
 */
int draw_sprite(Sprite *sprite, int x, int y);

/**
 * @brief Atualiza o ecrã copiando o conteúdo do back buffer para o frame buffer. Deve ser chamado para mostrar no ecrã todas as alterações feitas no back buffer.
 */
void draw_frame();


#endif
