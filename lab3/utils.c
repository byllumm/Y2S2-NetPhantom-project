#include <lcom/lcf.h>

#ifdef LAB3
uint32_t sys_inb_count = 0;
#endif

int (util_sys_inb)(int port, uint8_t *byte){
  uint32_t temp;

  if(sys_inb(port, &temp) != OK){
    return 1;
  }

  *byte = (uint8_t) temp;

  #ifdef LAB3
  sys_inb_count++;
  #endif

  return 0;
}


