#include "mouse.h"
#include "i8042.h"

int hook_id_mouse = 3;
uint8_t mouse_bytes[3];
uint8_t byte_index = 0;
uint8_t current_byte;
MouseInfo mouse_info = {0, 0, 100, 100};

int (mouse_subscribe_int)(uint8_t *bit_no){
  if(bit_no == NULL) {
    return 1;
  }

  hook_id_mouse = 3;
  *bit_no = hook_id_mouse;

  if(sys_irqsetpolicy(MOUSE_IRQ, IRQ_REENABLE | IRQ_EXCLUSIVE, &hook_id_mouse) != OK){
    return 1;
  }
  return 0;
}

int (mouse_unsubscribe_int)(){
  if(sys_irqrmpolicy(&hook_id_mouse) != OK){
    return 1;
  }

  return 0;
}

void (mouse_ih)() {
  if(read_KBC_output(KBC_OUT_BUF, &current_byte, 0) != 0) {
    printf("Error: Could not read byte from KBC\n");
    return;
  };
}

void (mouse_sync_bytes)() {
  if (byte_index == 0 && (current_byte & BIT(3))) {
    mouse_bytes[byte_index++] = current_byte;
  }

  else if (byte_index > 0) {
    mouse_bytes[byte_index++] = current_byte;
  }
}

void (mouse_sync_info)() {
  mouse_info.right_button = mouse_bytes[0] & MOUSE_RB;
  mouse_info.left_button = mouse_bytes[0] & MOUSE_LB;

  if(mouse_bytes[0] & MOUSE_X_OVERFLOW || mouse_bytes[0] & MOUSE_Y_OVERFLOW){
    return;
  }

  int16_t delta_x, delta_y;

  if (mouse_bytes[0] & MOUSE_X_SIGNAL) {
    delta_x = mouse_info.x + (int16_t)(0xFF00 | mouse_bytes[1]);
  }
  else {
    delta_x = mouse_info.x + mouse_bytes[1];
  }

  if(mouse_bytes[0] & MOUSE_Y_SIGNAL) {
    delta_y = mouse_info.y - (int16_t)(0xFF00 | mouse_bytes[2]);
  }
  else {
    delta_y = mouse_info.y - mouse_bytes[2];
  }

    if (delta_x < 0 || delta_x > mode_info.XResolution || delta_y < 0 || delta_y > mode_info.YResolution) {
      return;
    }
    mouse_info.x = delta_x;
    mouse_info.y = delta_y;
}

int (mouse_write)(uint8_t command) {

  uint8_t attemps = 10;
  uint8_t response;

  do {
    attemps--;
    if (write_KBC_command(KBC_CMD_REG, WRITE_BYTE_MOUSE)) {
      return 1;
    }

    if (write_KBC_command(KBC_OUT_BUF, command)){ 
      return 1;
    }

    tickdelay(micros_to_ticks(DELAY_US));

    if (util_sys_inb(KBC_OUT_BUF, &response)) {
      return 1;
    }

    if (response == ACK){
      return 0;
    }

  } while (response != ACK && attemps);

  return 1;
}
