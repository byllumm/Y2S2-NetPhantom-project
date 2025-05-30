/**
 * @file sprite.h
 * @brief Definições e funções para criação e gestão de sprites gráficos.
 */
#ifndef _SPRITE_H_
#define _SPRITE_H_

#include "../io_devices/videocard/graphics.h"

/**
 * @struct Sprite
 * @brief Representa uma imagem 2D com largura, altura e um array de cores.
 */
typedef struct {
  uint16_t height;   /**< Altura do sprite em pixels */
  uint16_t width;    /**< Largura do sprite em pixels */
  uint32_t *colors;  /**< Array de cores dos pixels do sprite (formato 0xRRGGBB) */
} Sprite;


/**
 * @brief Cria um sprite a partir de um mapa XPM. Carrega a imagem XPM, aloca memória e inicializa a estrutura Sprite.
 * @param sprite Mapa XPM que representa o sprite.
 * @return Sprite* Pointer para o sprite criado em caso de sucesso. NULL se falhar a alocação de memória ou o carregamento da imagem.
 */
Sprite *create_sprite(xpm_map_t sprite);

/**
 * @brief Liberta a memória associada a um sprite. Deve ser chamado para evitar leaks de memória após o sprite deixar de ser necessário.
 * @param sprite Ponteiro para o sprite a ser destruído.
 */
void destroy_sprite(Sprite *sprite);

#endif
