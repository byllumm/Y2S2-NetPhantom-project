/**
 * @file graphics.h
 * @brief Interface para o controlo do modo gráfico.
 */
#ifndef _GRAPHICS_H_
#define _GRAPHICS_H_

#include <lcom/lcf.h>
#include <stdint.h>
#include "VBE.h"


extern vbe_mode_info_t mode_info;    /**< Informações do modo gráfico atual */
extern uint8_t* frame_buffer;        /**< Ponteiro para o buffer de vídeo (VRAM) */
extern uint8_t* back_buffer;         /**< Buffer auxiliar para desenho */
extern unsigned int vram_size;       /**< Tamanho da VRAM em bytes */

/**
 * @brief Configura o modo gráfico. Define o modo gráfico usando a BIOS via interrupção 0x10.
 * @param mode Modo gráfico a configurar.
 * @return 0 em sucesso, 1 em caso de erro.
 */
int (set_graphics_mode)(uint16_t mode);


/**
 * @brief Mapeia o frame buffer para acesso direto à VRAM. Obtém informações do modo gráfico, mapeia a memória física da VRAM para o espaço de endereçamento do processo e aloca um back buffer.
 * @param mode Modo gráfico para configurar o mapeamento.
 * @return 0 em sucesso, 1 em caso de falha.
 */
int (set_frame_buffer)(uint16_t mode);

/**
 * @brief Desenha um pixel no buffer de vídeo. Coloca a cor especificada no pixel (x, y) no back_buffer.
 * @param x Coordenada horizontal do pixel.
 * @param y Coordenada vertical do pixel.
 * @param color Cor a desenhar (formato depende do modo gráfico).
 * @return 0 em sucesso, 1 se coordenadas inválidas ou falha na cópia.
 */
int draw_pixel(uint16_t x, uint16_t y, uint32_t color);


/**
 * @brief Desenha uma linha horizontal. Desenha uma linha horizontal de comprimento `len` que começa em (x, y).
 * @param x Coordenada horizontal inicial.
 * @param y Coordenada vertical da linha.
 * @param len Comprimento da linha.
 * @param color Cor da linha.
 * @return 0 em sucesso, 1 se draw_pixel falhar.
 */
int (draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color);

/**
 * @brief Desenha uma linha vertical. Desenha uma linha vertical de comprimento `len` começando em (x, y).
 * @param x Coordenada horizontal da linha.
 * @param y Coordenada vertical inicial.
 * @param len Comprimento da linha.
 * @param color Cor da linha.
 * @return 0 em sucesso, 1 se draw_pixel falhar.
 */
int draw_vline(uint16_t x, uint16_t y, uint16_t len, uint32_t color);

/**
 * @brief Desenha um retângulo preenchido. Desenha um retângulo preenchido com a cor especificada. 
 * @param x Coordenada horizontal do canto superior esquerdo.
 * @param y Coordenada vertical do canto superior esquerdo.
 * @param width Largura do retângulo.
 * @param height Altura do retângulo.
 * @param color Cor do retângulo.
 * @return 0 em sucesso, 1 se draw_hline falhar.
 */
int (draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color);

/**
 * @brief Desenha o contorno de um retângulo. Desenha as bordas do retângulo especificado com a cor dada. 
 * @param x Coordenada horizontal do canto superior esquerdo.
 * @param y Coordenada vertical do canto superior esquerdo.
 * @param width Largura do retângulo.
 * @param height Altura do retângulo.
 * @param color Cor do contorno.
 * @return 0 em sucesso, 1 se alguma linha falhar.
 */
int draw_rectangle_outline(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color);


/**
 * @brief Desenha um círculo preenchido. Desenha um círculo sólido centrado em (cx, cy) com o raio e cor dados.
 * @param cx Coordenada horizontal do centro.
 * @param cy Coordenada vertical do centro.
 * @param radius Raio do círculo.
 * @param color Cor do círculo.
 * @return 0 em sucesso, 1 se draw_pixel falhar.
 */
int draw_circle(uint16_t cx, uint16_t cy, uint16_t radius, uint32_t color);


/**
 * @brief Desenha uma circunferência (contorno do círculo). Desenha apenas o contorno da circunferência centrada em (cx, cy).
 * @param cx Coordenada horizontal do centro.
 * @param cy Coordenada vertical do centro.
 * @param radius Raio da circunferência.
 * @param color Cor da circunferência.
 * @return 0 em sucesso, 1 se draw_pixel falhar.
 */
int draw_circunference(uint16_t cx, uint16_t cy, uint16_t radius, uint32_t color);


/**
 * @brief Desenha um pixel grosso (3x3 pixels). Desenha um pixel "grosso" centrado em (x, y) com cor especificada.
 *
 * @param x Coordenada horizontal do centro.
 * @param y Coordenada vertical do centro.
 * @param color Cor do pixel.
 * @return 0 em sucesso, 1 se algum draw_pixel falhar.
 */
int draw_thick_pixel(int x, int y, uint32_t color);


/**
 * @brief Desenha uma linha entre dois pontos. Utiliza algoritmo de Bresenham para desenhar uma linha de (x0,y0) a (x1,y1). Os pixels desenhados são grossos (3x3).
 * @param x0 Coordenada horizontal do ponto inicial.
 * @param y0 Coordenada vertical do ponto inicial.
 * @param x1 Coordenada horizontal do ponto final.
 * @param y1 Coordenada vertical do ponto final.
 * @param color Cor da linha.
 * @return 0 em sucesso, 1 se draw_thick_pixel falhar.
 */
int draw_line(int x0, int y0, int x1, int y1, uint32_t color);

/**
 * @brief Desenha um XPM na posição dada. Carrega uma imagem XPM e desenha na posição (x,y).
 *
 * @param xpm Mapa XPM a desenhar.
 * @param x Coordenada horizontal do canto superior esquerdo.
 * @param y Coordenada vertical do canto superior esquerdo.
 * @return 0 em sucesso, 1 se draw_pixel falhar.
 */
int (draw_xpm)(xpm_map_t xpm, uint16_t x, uint16_t y);

#endif
