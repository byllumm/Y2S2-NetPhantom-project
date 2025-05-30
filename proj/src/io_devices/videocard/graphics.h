#ifndef _GRAPHICS_H_
#define _GRAPHICS_H_

#include <lcom/lcf.h>
#include <stdint.h>
#include "VBE.h"

extern vbe_mode_info_t mode_info;
extern uint8_t* frame_buffer;
extern uint8_t* back_buffer;
extern unsigned int vram_size;


/**
 * 
 * @brief configura o modo gráfico
 * @param mode é o modo em que vamos pôr o gráfico
 * @return 0 em caso de sucesso e 1 em caso de a system call falhar
 * 
 */

int (set_graphics_mode)(uint16_t mode);

/**
 * 
 * @brief mapeia o frame buffer para o acesso direto ao ecra
 * (VRAM)
 * @param mode é o modo que vai ser usado para configurar o mapeamento
 * @return 0 em caso de sucesso e 1 no caso de falhar ao preencher o mode_info ou se o pedido para aceder á memoria fisica falhar ou se a alocaçao de memoria 
 * virtual falhar ou se falhar alocar memoria para o back_buffer(cópia do que vai para o VRAM)
 * 
 */

int (set_frame_buffer)(uint16_t mode);

/**
 * 
 * @brief coloca uma certa cor no pixel indicado por x e y
 * @param x coordenada horizontal do pixel que queremos colocar a cor
 * @param  y coordenada vertical do pixel que queremos colocar a cor
 * @param color que se quer por no pixel
 * @return 0 em caso de sucesso e 1 se x ou y estiver fora dos limites ou se a cópia dos bytes da cor para o buffer falhar
 * 
 */

int draw_pixel(uint16_t x, uint16_t y, uint32_t color);

/**
 * 
 * @brief desenha uma linha horizontal
 * @param x coordenada horizontal inicial da linha
 * @param y coordenada vertical da linha
 * @param len é a distancia da linha
 * @param color é a cor que se vai colocar nos pixels da linha
 * @return 0 em caso de sucesso e 1 se draw pixel falhar que indicaria que ou x ou y(ou os dois) estaria fora dos limites ou que a cópia dos bytes para o buffer falhou
 * 
 */

int (draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color);

/**
 * 
 * @brief desenha uma linha vertical
 * @param x coordenada horizontal da linha
 * @param y coordenada vertical inicial da linha
 * @param len é a distancia da linha
 * @param color é a cor que se vai colocar nos pixels da linha
 * @return 0 em caso de sucesso ou 1 se draw pixel falhar que indicaria que ou x ou y(ou os dois) estaria fora dos limites ou que a cópia dos bytes para o buffer falhou
 * 
 */

int draw_vline(uint16_t x, uint16_t y, uint16_t len, uint32_t color);

/**
 * 
 * @brief desenha um retângulo
 * @param x coordenada horizontal incial do retangulo(será a de menor valor)
 * @param y coordenada vertical inicial do retangulo(será a de menor valor)
 * @param width é a largura do retangulo(o retangulo vai estar entre x e x+width)
 * @param height é a altura do retangulo(o retangulo vai estar entre y e y+height)
 * @param color é a cor que se vai colocar nos pixels do retangulo
 * @return 0 em caso de sucesso ou 1 se desenhar a linha horizontal falhar
 * 
 */

int (draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color);

/**
 * 
 * @brief desenha o contorno do retangulo
 * @param x coordenada horizontal inicial do retangulo(vai ser usada para o inicio da linha horizontal com altura y)
 * @param y coordenada vertical inicial do retangulo(vai ser para o inicio da linha vertical com com coordenada no eixo x =x)
 * @param width é a largura do retangulo(vai ser usada para definir o limite das linhas horizontais do contorno)
 * @param height é a altura do retangulo(vai ser usada para definir o limite das linhas verticais do contorno)
 * @param color é a cor para o contorno do retangulo 
 * @return 0 em caso de sucesso e 1 no caso de alguma das linhas do contorno falhar a ser desenhada
 * 
 */

int draw_rectangle_outline(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color);

/**
 * 
 * @brief desenha um circulo
 * @param cx coordenada horizontal do centro do circulo
 * @param cy coordenada vertical do centro do circulo
 * @param radius é o raio do circulo
 * @param color é a cor de que o circulo vai ficar pintado
 * @return 0 em caso de sucesso e 1 se uma das vezes que draw pixel for chamada falhar
 * 
 */

int draw_circle(uint16_t cx, uint16_t cy, uint16_t radius, uint32_t color);

/**
 * 
 * @brief 
 * @param cx coordenada horizontal do centro da circunferencia
 * @param cy coordenada vertical do centro da circunferencia
 * @param radius é o raio da circunferencia
 * @param color é a cor de que a circunferencia vai ser pintada
 * @return 0 em caso de sucesso e 1 se uma das vezes que draw pixel for chamada falhar
 * 
 */

int draw_circunference(uint16_t cx, uint16_t cy, uint16_t radius, uint32_t color);

/**
 * 
 * @brief desenha um pixel grosso que basicamente tem 3 pixels no eixo x e 3 no eixo y
 * @param x coordenada horizontal que fica no centro do pixel
 * @param y coordenada vertical que fica no centro do pixel
 * @param color vai ser a cor do pixel 
 * @return 0 em caso de sucesso e 1 se um dos draw pixel falhar
 * 
 */

int draw_thick_pixel(int x, int y, uint32_t color);

/**
 * 
 * @brief 
 * @param x0
 * @param y0
 * @param x1
 * @param y1
 * @param color
 * @return 
 * 
 */

int draw_line(int x0, int y0, int x1, int y1, uint32_t color);

/**
 * 
 * @brief 
 * @param xpm
 * @param x
 * @param y
 * @return 
 * 
 */

int (draw_xpm)(xpm_map_t xpm, uint16_t x, uint16_t y);

#endif
