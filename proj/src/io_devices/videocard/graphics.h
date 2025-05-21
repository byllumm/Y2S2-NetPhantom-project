#ifndef _GRAPHICS_H_
#define _GRAPHICS_H_

#include <lcom/lcf.h>
#include <stdint.h>
#include "VBE.h"

extern vbe_mode_info_t mode_info;
extern uint8_t* frame_buffer;
extern uint8_t* back_buffer;
extern unsigned int vram_size;

int (set_graphics_mode)(uint16_t mode);

int (set_frame_buffer)(uint16_t mode);

int draw_pixel(uint16_t x, uint16_t y, uint32_t color);

int (draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color);

int (draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color);

int draw_circle(uint16_t cx, uint16_t cy, uint16_t radius, uint32_t color);

int (draw_xpm)(xpm_map_t xpm, uint16_t x, uint16_t y);

#endif
