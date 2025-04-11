#include "mouse.h"

int mouse_hook_id = 3;
uint8_t byte_index = 0;
uint8_t packet_bytes[3];
uint8_t current_byte;

int mouse_subscribe_int(uint8_t *bit_no){
  *bit_no = mouse_hook_id;
  if(sys_irqsetpolicy(IRQ12, IRQ_REENABLE | IRQ_EXCLUSIVE, &mouse_hook_id) != OK){
    return 1;
  }
  return 0;
}

int mouse_unsubscribe_int(){
  if(sys_irqrmpolicy(&mouse_hook_id) != OK){
    return 1;
  }
  return 0;
}

void (mouse_ih)(){
  if(read_kbc_output(&current_byte)){
    printf("Error: Reading mouse byte");
  }
    if (byte_index == 0 && (current_byte & BIT(3))) {
    packet_bytes[byte_index++]= current_byte;
  }

  else if (byte_index > 0) {
    packet_bytes[byte_index++] = current_byte;
  }
}

void parse_packet(struct packet* p){
  p->bytes[0] = packet_bytes[0];
  p->bytes[1] = packet_bytes[1];
  p->bytes[2] = packet_bytes[2];

  p->lb = packet_bytes[0] & BIT(0);
  p->rb = packet_bytes[0] & BIT(1);
  p->mb = packet_bytes[0] & BIT(2);
  p->x_ov = packet_bytes[0] & BIT(6);
  p->y_ov = packet_bytes[0] & BIT(7);

  if(packet_bytes[0] & BIT(4)){
    p->delta_x = packet_bytes[1] | 0XFF00;
  }
  else {
    p->delta_x = packet_bytes[1];
  }

  if(packet_bytes[0] & BIT(5)){
    p->delta_y = packet_bytes[2] | 0xFF00;
  }
  else {
    p->delta_y = packet_bytes[2];
  }

}

int mouse_cmd_write(uint8_t command) {

  uint8_t attemps = 10;
  uint8_t response;

  do {
    attemps--;
    if (write_kbc_command(KBC_CMD_REG, MOUSE_REQUEST) != 0){
      return 1;
    }

    if (write_kbc_command(KBC_OUT_BUF, command) != 0){
      return 1;
    }

    tickdelay(micros_to_ticks(DELAY_US));

    if (util_sys_inb(KBC_OUT_BUF, &response) != 0){
      return 1;
    }

    if (response == ACK){
      return 0;
    }
  } while (response != ACK && attemps);

  return 1;
}
