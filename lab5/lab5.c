#include <lcom/lcf.h>

#include <lcom/lab5.h>

#include <stdint.h>
#include <stdio.h>

#include "graphics.h"
#include "keyboard.h"
#include "constants.h"

extern uint8_t scancode;
extern int counter;
extern vbe_mode_info_t modeInfo;

// Any header files included below this line should have been created by you

int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  // [comment this out if you don't want/need it]
  lcf_trace_calls("/home/lcom/labs/lab5/trace.txt");

  // enables to save the output of printf function calls on a file
  // [comment this out if you don't want/need it]
  lcf_log_output("/home/lcom/labs/lab5/output.txt");

  // handles control over to LCF
  // [LCF handles command line arguments and invokes the right function]
  if (lcf_start(argc, argv))
    return 1;

  // LCF clean up tasks
  // [must be the last statement before return]
  lcf_cleanup();

  return 0;
}

int(video_test_init)(uint16_t mode, uint8_t delay) {
  if(set_graphics_mode(mode) != 0) {
    return 1;
  }

  sleep(delay);

  if(vg_exit() != 0) {
    printf("vg_exit() failed when resetting mode\n");
    return 1;
  }

  return 0;
}

int(video_test_rectangle)(uint16_t mode, uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color) {

  if(mapping_vram(mode) != 0){
    return 1;
  }

  if(set_graphics_mode(mode) != 0) {
    return 1;
  }

  uint32_t newColor;
  if(normalize_color(color, &newColor) != 0) {
    return 1;
  }

  for(uint16_t i = 0; i < height; i++) {
    if(vg_draw_hline(x, y+i, width, newColor) != 0){
      printf("vg_draw_hline failed\n");
      return 1;
    }
  }

  if(detect_esc_key() != 0){
    return 1;
  }

  if(vg_exit() != 0){
    return 1;
  }

  return 0;
}

int(video_test_pattern)(uint16_t mode, uint8_t no_rectangles, uint32_t first, uint8_t step) {
  
  if(mapping_vram(mode) != 0) {
    return 1;
  }

  if(set_graphics_mode(mode) != 0) {
    return 1;
  }

  int horizontal = modeInfo.XResolution / no_rectangles;
  int vertical = modeInfo.YResolution / no_rectangles;

  for(uint8_t i = 0; i < no_rectangles; i++) {
    for(uint8_t j = 0; j < no_rectangles; j++) {

      uint32_t color;

      if(modeInfo.MemoryModel == DIRECT_COLOR) {
        uint32_t r = red(j, step, first);
        uint32_t g = green(i, step, first);
        uint32_t b = blue(i, j, step, first);
        color = (r << modeInfo.RedFieldPosition) | (g << modeInfo.GreenFieldPosition) | (b << modeInfo.BlueFieldPosition);
      }

      else {
        color = (first + (i * no_rectangles + j) * step) % (1 << modeInfo.BitsPerPixel);
      }

      if(vg_draw_rectangle(j * horizontal, i * vertical, horizontal, vertical, color) != 0){
        return 1;
      }
    }
  }

  if(detect_esc_key() != 0){
    return 1;
  }

  if(vg_exit() != 0){
    return 1;
  }

  return 0;
}

int(video_test_xpm)(xpm_map_t xpm, uint16_t x, uint16_t y) {
  
  if(mapping_vram(0x105) != 0){
    return 1;
  }

  if(set_graphics_mode(0x105) != 0){
    return 1;
  }

  if(display_xpm(xpm, x, y) != 0){
    return 1;
  }

  if(detect_esc_key() != 0) {
    return 1;
  }

  if(vg_exit() != 0){
    return 1;
  }

  return 0;
}

int(video_test_move)(xpm_map_t xpm, uint16_t xi, uint16_t yi, uint16_t xf, uint16_t yf, int16_t speed, uint8_t fr_rate) {

  int ipc_status, r;
  message msg;
  uint8_t bit_no_timer, bit_no_keyboard;

  bool is_horizontal;

  if(xi == xf && yi < yf) {
    is_horizontal = false;
  }
  else if(yi == yf && xi < xf) {
    is_horizontal = true;
  }
  else {
    return 1;
  }

  if(keyboard_subscribe_int(&bit_no_keyboard) != 0){
    return 1;
  }

  if(timer_subscribe_int(&bit_no_timer) != 0){
    keyboard_unsubscribe_int();
    return 1;
  }

  if(timer_set_frequency(0, fr_rate) != 0) {
    return 1;
  }

  if(mapping_vram(0x105) != 0) {
    return 1;
  }

  if(set_graphics_mode(0x105) != 0) {
    return 1;
  }

  xpm_image_t img;
  uint8_t *map = xpm_load(xpm, XPM_INDEXED, &img);

  if(map == NULL) {
    return 1;
  }

  if(draw_xpm_at(map, img, xi, yi) != 0) {
    return 1;
  }


  int irq_set_timer = BIT(bit_no_timer);
  int irq_set_keyboard = BIT(bit_no_keyboard);

  while(scancode != ESC_BREAK && (xi < xf || yi < yf)) {

    if((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
      printf("driver_receive failed with: %d", r);
      continue;
    }

    if(is_ipc_notify(ipc_status)) {
      switch(_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:

          if(msg.m_notify.interrupts & irq_set_keyboard) {
            keyboard_ih();
          }

          if(msg.m_notify.interrupts & irq_set_timer) {
            if (vg_draw_rectangle(xi, yi, img.width, img.height, 0xFFFFFF) != 0) {
              return 1;
            }

            if (speed > 0) {
              if (is_horizontal) {
                xi += speed;
                if (xi > xf) xi = xf;
              }
              else {
                yi += speed;
                if (yi > yf) yi = yf;
              }
            }
            
            else {
              static int frame_counter = 0;
              frame_counter++;
              if (frame_counter >= -speed) {
                frame_counter = 0;
                if (is_horizontal) {
                  xi += 1;
                  if (xi > xf) xi = xf;
                } 
                
                else {
                  yi += 1;
                  if (yi > yf) yi = yf;
                }
              }
            }

            if(draw_xpm_at(map, img, xi, yi) != 0) {
              return 1;
            }
          }
      }
    }
  }

  if(vg_exit() != 0) {
    return 1;
  }

  if(keyboard_unsubscribe_int() != 0){
    return 1;
  }

  if(timer_unsubscribe_int() != 0){
    return 1;
  }

  return 0;
}
