#ifndef _GRAPHICS_H_
#define _GRAPHICS_H_

#include <lcom/lcf.h>

vbe_mode_info_t modeInfo;
uint8_t* frameBuffer;

int set_graphics_mode(uint16_t mode);
int mapping_vram(uint16_t mode);
int (vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color);
int (vg_draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color);
int draw_pixel(uint16_t x, uint16_t y, uint32_t color);
int display_xpm(xpm_map_t xpm, uint16_t x, uint16_t y);
int draw_xpm_at(uint8_t *map, xpm_image_t img, uint16_t x, uint16_t y);

int normalize_color(uint32_t color, uint32_t* newColor);
uint32_t red(unsigned n, uint8_t step, uint32_t first);
uint32_t green(unsigned n, uint8_t step, uint32_t first);
uint32_t blue(unsigned n, unsigned m, uint8_t step, uint32_t first);

#endif
