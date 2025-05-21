#include "KBC.h"

int(read_KBC_status)(uint8_t* status) {
  return util_sys_inb(KBC_STATUS_REG, status);
}

int(read_KBC_output)(uint8_t port, uint8_t *output, uint8_t mouse) {
  uint8_t status;
  uint8_t attempts = 10;

  while(attempts) {

    if(read_KBC_status(&status) != 0) {
      printf("Error: Could not read KBC status\n");
      return 1;
    }

    if((status & KBC_FULL_OUT_BUF) != 0) {

      if(util_sys_inb(KBC_OUT_BUF, output) != 0) {
        printf("Error: Could not read output\n");
        return 1;
      }

      if((status & (KBC_PARITY_ERR | KBC_TIMEOUT_ERR)) != 0) {
        printf("Error: Parity or timeouterror\n");
        return 1;
      }

      if(mouse && !(status & KBC_STATUS_AUX)) {
        printf("Error: Mouse output not found\n");
        return 1;
      }

      if(!mouse && (status & KBC_STATUS_AUX)) {
        printf("Error: Keyboard output not found\n");
        return 1;
      }

      return 0;
    }

    tickdelay(micros_to_ticks(DELAY_US));
    attempts--;
  }

  return 1;
}

int (write_KBC_command)(uint8_t port, uint8_t command_byte){

  uint8_t status;
  uint8_t attempts = 10;

  while(attempts) {

    if(read_KBC_status(&status) != 0){
      printf("Error: Could not read KBC status\n");
      return 1;
    }

    if(!(status & KBC_FULL_IN_BUF)){

      if(sys_outb(port, command_byte) != OK){
        printf("Error: Could not write command byte\n");
        return 1;
      }

      return 0;
    }

    tickdelay(micros_to_ticks(DELAY_US));
    attempts--;
  }

  return 1;
}
