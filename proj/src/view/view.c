#include "view.h"

Sprite *mouse_sprite = NULL;

void setup_view() {
  mouse_sprite = create_sprite((xpm_map_t) mouse_xpm);
}

void teardown_view() {
  destroy_sprite(mouse_sprite);
}

void draw_mouse() {
  draw_sprite(mouse_sprite, mouse_info.x, mouse_info.y);
}

void clear_screen(uint32_t color) {
  for(uint16_t y = 0; y < mode_info.YResolution; y++) {
    for(uint16_t x = 0; x < mode_info.XResolution; x++) {
      draw_pixel(x, y, color);
    }
  }
}

int draw_sprite(Sprite* sprite, int x, int y) {
  uint16_t height = sprite->height;
  uint16_t width = sprite->width;
  uint32_t current_color;

  for(int h = 0; h < height; h++) {
    for(int w = 0; w < width; w++) {
      current_color = sprite->colors[w + h * width];
      if(current_color == 0x123456) continue;
      if(draw_pixel(x + w, y + h, current_color) != 0) return 1;
    }
  }
  return 0;
}

void draw_frame() {
  memcpy(frame_buffer, back_buffer, vram_size);
}

