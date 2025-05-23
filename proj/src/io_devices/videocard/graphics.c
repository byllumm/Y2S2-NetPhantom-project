#include "graphics.h"

vbe_mode_info_t mode_info;
uint8_t* frame_buffer;
uint8_t* back_buffer;
unsigned int vram_size;

int (set_graphics_mode)(uint16_t mode) {
  reg86_t r;

  memset(&r, 0, sizeof(r));
  r.ah = 0x4F;
  r.al = 0x02;
  r.bx = mode | BIT(14);
  r.intno = 0x10;

  if(sys_int86(&r) != OK) {
    printf("Error: Setting graphics mode failed\n");
    return 1;
  }

  return 0;
}

int (set_frame_buffer)(uint16_t mode) {

  memset(&mode_info, 0, sizeof(mode_info));
  if (vbe_get_mode_info(mode, &mode_info) != OK) {
    printf("Error: vbe_get_mode_info failed\n");
    return 1;
  }

  unsigned int frame_size = (mode_info.XResolution * mode_info.YResolution * mode_info.BitsPerPixel) / 8;
  vram_size = frame_size;

  int r;
  struct minix_mem_range mr;
  mr.mr_base = mode_info.PhysBasePtr;
  mr.mr_limit = mr.mr_base + frame_size;

  if((r = sys_privctl(SELF, SYS_PRIV_ADD_MEM, &mr)) != OK) {
    printf("sys_privctl (ADD_MEM) failed: %d\n", r);
    return 1;
  }

  frame_buffer = vm_map_phys(SELF, (void*) mr.mr_base, frame_size);
  if(frame_buffer == NULL) {
    printf("vm_map_phys failed\n");
    return 1;
  }

  back_buffer = malloc(frame_size);
  if (back_buffer == NULL) {
    printf("Failed to allocate back buffer\n");
    return 1;
  }

  return 0;
}

int draw_pixel(uint16_t x, uint16_t y, uint32_t color) {
  if(x >= mode_info.XResolution || y >= mode_info.YResolution) {
    return 1;
  }

  uint32_t bytesPerPixel = (mode_info.BitsPerPixel + 7) / 8;
  uint32_t offset = (y * mode_info.XResolution + x) * bytesPerPixel;
  
  if(memcpy(&back_buffer[offset], &color, bytesPerPixel) == NULL){
    return 1;
  }

  return 0;
}

int (draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color) {

  for (unsigned i = 0 ; i < len ; i++) {

    if (draw_pixel(x+i, y, color) != 0){
      return 1;
    }
  }
  return 0;
}

int draw_vline(uint16_t x, uint16_t y, uint16_t len, uint32_t color) {

  for(unsigned i = 0; i < len; i++) {
    if(draw_pixel(x, y+i, color) != 0) {
      return 1;
    }
  }

  return 0;
}

int (draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color) {
  for(unsigned i = 0; i < height ; i++) {
    if (draw_hline(x, y+i, width, color) != 0) {
      vg_exit();
      return 1;
    }
  }
  return 0;
}

int draw_rectangle_outline(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color) {
  if(draw_hline(x, y, width, color) != 0) return 1;
  if(draw_hline(x, y + height - 1, width, color) != 0) return 1;
  if(draw_vline(x, y, height, color) != 0) return 1;
  if(draw_vline(x + width - 1, y, height, color) != 0) return 1;
  return 0;
}

int draw_circle(uint16_t cx, uint16_t cy, uint16_t radius, uint32_t color) {
  for(int y = -radius; y <= radius; y++) {
    for(int x = -radius; x <= radius; x++) {
      if(x*x + y*y <= radius*radius) {
        if(draw_pixel(cx + x, cy + y, color) != 0){
          return 1;
        }
      }
    }
  }
  return 0;
}

int draw_circunference(uint16_t cx, uint16_t cy, uint16_t radius, uint32_t color) {
  int inner_radius = radius - 3;
  if(inner_radius < 0) inner_radius = 0;

  for(int y = -radius; y <= radius; y++) {
    for(int x = -radius; x <= radius; x++) {
      int dist_sq = x*x + y*y;

      if(dist_sq <= radius*radius && dist_sq >= inner_radius * inner_radius) {
        if(draw_pixel(cx + x, cy + y, color) != 0) {
          return 1;
        }
      }
    }
  }
  return 0;
}

int draw_thick_pixel(int x, int y, uint32_t color) {
  for(int dx = -1; dx <= 1; dx++) {
    for(int dy = -1; dy <= 1; dy++) {
      if(draw_pixel(x + dx, y + dy, color) != 0){
        return 1;
      }
    }
  }
  return 0;
}

int draw_line(int x0, int y0, int x1, int y1, uint32_t color) {
  int dx = abs(x1 - x0);
  int sx = x0 < x1 ? 1 : -1;
  int dy = abs(y1 - y0);
  int sy = y0 < y1 ? 1 : -1;
  int err = dx - dy;

  while(true) {
    draw_thick_pixel(x0, y0, color);

    if(x0 == x1 && y0 == y1) break;

    int e2 = 2 * err;

    if(e2 >= -dy) {
      err -= dy;
      x0 += sx;
    }

    if(e2 <= dx) {
      err += dx;
      y0 += sy;
    }
  }
  
  return 0;
}

int (draw_xpm)(xpm_map_t xpm, uint16_t x, uint16_t y) {
  xpm_image_t img;

  uint32_t *colors = (uint32_t *) xpm_load(xpm, XPM_8_8_8_8, &img);

  for (int h = 0 ; h < img.height ; h++) {
    for (int w = 0 ; w < img.width ; w++) {
      if (draw_pixel(x + w, y + h, colors[w + h * img.width])){
        return 1;
      }
    }
  }
  return 0;
}
