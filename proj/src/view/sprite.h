#ifndef _SPRITE_H_
#define _SPRITE_H_

#include "../io_devices/videocard/graphics.h"

typedef struct {
  uint16_t height;
  uint16_t width;
  uint32_t *colors;
} Sprite;

/**
 * 
 * @brief cria um sprite
 * @param sprite
 * @return pointer para a sprite criada em caso de sucesso e NULL se a alocação de memoria falhar ou se o carregamento de imagem falhar
 * 
 */

Sprite *create_sprite(xpm_map_t sprite);

/**
 * 
 * @brief destroi um sprite
 * @param sprite pointer para o sprite que vai ser destruído
 * 
 */

void destroy_sprite(Sprite *sprite);

#endif
