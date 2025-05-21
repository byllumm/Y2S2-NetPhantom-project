#ifndef _SPRITE_H_
#define _SPRITE_H_

#include "../io_devices/videocard/graphics.h"

typedef struct {
  uint16_t height;
  uint16_t width;
  uint32_t *colors;
} Sprite;

Sprite *create_sprite(xpm_map_t sprite);

void destroy_sprite(Sprite *sprite);

#endif
