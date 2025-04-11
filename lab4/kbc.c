#include "kbc.h"

int read_kbc_status(uint8_t* status) {
  return util_sys_inb(KBC_STATUS_REG, status);
}

int read_kbc_output(uint8_t *output) {
  uint8_t status;
  uint8_t attempts = 10;
  
  while (attempts) {
    if (read_kbc_status(&status) != 0) {               
      return 1;
    }

    if(status & (KBC_PARITY_ERROR | KBC_TIMEOUT_ERROR)){
      return 1;
    }
    
    if (status & KBC_STATUS_OUT_BUF) {  

      if(util_sys_inb(KBC_OUT_BUF, output) != 0){
        return 1;
      }
      
      return 0;
    }
    
    tickdelay(micros_to_ticks(DELAY_US));
    attempts--;
  }
  return 1;
}

int write_kbc_command(uint8_t port, uint8_t command_byte){
  uint8_t status;
  uint8_t attempts = 10;

  while(attempts){
    if(read_kbc_status(&status) != 0){
      return 1;
    }

    if(!(status & KBC_STATUS_IN_BUF)){
      if(sys_outb(port, command_byte) != OK){
        return 1;
      }

      return 0;
    }

    tickdelay(micros_to_ticks(DELAY_US));
    attempts--;
  }

  return 1;
}
