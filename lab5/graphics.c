#include <lcom/lcf.h>
#include <stdint.h>
#include "graphics.h"

int set_graphics_mode(uint16_t mode) {
  reg86_t r;
  
  memset(&r, 0, sizeof(r));
  r.ah = 0x4F;
  r.al = 0x02;
  r.bx = BIT(14) | mode;
  r.intno = 0x10;
  
  if(sys_int86(&r) != OK) {
    printf("sys_int86() failed on setting mode\n");
    return 1;
  }
  
  return 0;
}

int mapping_vram(uint16_t mode) {
  
  memset(&modeInfo, 0, sizeof(modeInfo));
  if(vbe_get_mode_info(mode, &modeInfo) != OK){
    printf("vbe_get_mode_info failed\n");
    return 1;
  }
  
  unsigned int vramSize = modeInfo.XResolution * modeInfo.YResolution * ((modeInfo.BitsPerPixel + 7) / 8);
  
  int r;
  struct minix_mem_range mr;
  mr.mr_base = modeInfo.PhysBasePtr;
  mr.mr_limit = mr.mr_base + vramSize;
  
  if((r = sys_privctl(SELF, SYS_PRIV_ADD_MEM, &mr)) != OK) {
    printf("sys_privctl (ADD_MEM) failed: %d\n", r);
    return 1;
  }
  
  frameBuffer = vm_map_phys(SELF, (void*) mr.mr_base, vramSize);
  if(frameBuffer == NULL) {
    printf("vm_map_phys failed\n");
    return 1;
  }
  return 0;
}

int (vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color) {
  
  if(x > modeInfo.XResolution || y > modeInfo.YResolution) {
    return 1;
  }
  
  uint32_t newColor;
  normalize_color(color, &newColor);
  
  uint8_t bytesPerPixel = (modeInfo.BitsPerPixel + 7) / 8;
  uint8_t* startAddress = (uint8_t*) frameBuffer + (y * modeInfo.BytesPerScanLine) + (x * bytesPerPixel);
  
  for(uint16_t i = 0; i < len; i++) {
    uint8_t* pixelAddress = startAddress + i * bytesPerPixel;
    
    for(uint8_t j = 0; j < bytesPerPixel; j++){
      pixelAddress[j] = (newColor >> (8 * j)) & 0xFF;
    }
  }
  
  return 0;
}

int (vg_draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color) {
  for(uint16_t i = 0; i < height; i++) {
    if(vg_draw_hline(x, y + i, width, color) != 0) {
      vg_exit();
      return 1;
    }
  }
  return 0;
}

int draw_pixel(uint16_t x, uint16_t y, uint32_t color) {
  if(x >= modeInfo.XResolution || y >= modeInfo.YResolution) {
    return 1;
  }

  uint32_t bytesPerPixel = (modeInfo.BitsPerPixel + 7) / 8;
  uint32_t offset = (y * modeInfo.XResolution + x) * bytesPerPixel;
  
  if(memcpy(&frameBuffer[offset], &color, bytesPerPixel) == NULL){
    return 1;
  }

  return 0;
}

int display_xpm(xpm_map_t xpm, uint16_t x, uint16_t y) {
  xpm_image_t img;

  uint8_t *map = xpm_load(xpm, XPM_INDEXED, &img);

  for(uint16_t i = 0; i < img.height; i++) {
    for(uint16_t j = 0; j < img.width; j++) {
      if(draw_pixel(x + j, y + i, *map) != 0){
        return 1;
      }
      map++;
    }
  }
  
  return 0;
}

int draw_xpm_at(uint8_t *map, xpm_image_t img, uint16_t x, uint16_t y) {
  uint8_t *original_map = map;
  
  for(uint16_t i = 0; i < img.height; i++) {
    for(uint16_t j = 0; j < img.width; j++) {
      if(draw_pixel(x + j, y + i, *map) != 0){
        return 1;
      }
      map++;
    }
  }
  
  map = original_map;
  return 0;
}

int normalize_color(uint32_t color, uint32_t* newColor) {
  if(modeInfo.BitsPerPixel == 32) {
    *newColor = color;
  }

  else {
    *newColor = color & (BIT(modeInfo.BitsPerPixel) - 1);
  }

  return 0;
}

uint32_t red(unsigned n, uint8_t step, uint32_t first) {
  return (((first >> modeInfo.RedFieldPosition) & ((1 << modeInfo.RedMaskSize) - 1)) + n * step) % (1 << modeInfo.RedMaskSize);
}

uint32_t green(unsigned n, uint8_t step, uint32_t first) {
  return (((first >> modeInfo.GreenFieldPosition) & ((1 << modeInfo.GreenMaskSize) - 1)) + n * step) % (1 << modeInfo.GreenMaskSize);
}
uint32_t blue(unsigned n, unsigned m, uint8_t step, uint32_t first) {
  return (((first >> modeInfo.BlueFieldPosition) & ((1 << modeInfo.BlueMaskSize) - 1)) + (n + m) * step) % (1 << modeInfo.BlueMaskSize);
}
