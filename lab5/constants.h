#ifndef _CONSTANTS_H_
#define _CONSTANTS_H_

#include <lcom/lcf.h>

#define KBC_STATUS_REG 0x64
#define KBC_OUT_BUF 0x60
#define KBC_STATUS_OUT_BUF BIT(0)
#define KBC_STATUS_TIMEOUT BIT(6)
#define KBC_STATUS_PARITY BIT(7)
#define TWO_BYTE_CODE 0xE0
#define ESC_BREAK 0x81

#define DIRECT_COLOR 0x06
#define INDEXED_COLOR 0x105

#define TIMER_FREQ 1193182
#define TIMER_0    0x40 
#define TIMER_CTRL 0x43
#define TIMER_SEL0   0x00 
#define TIMER_SEL1   BIT(6)
#define TIMER_SEL2   BIT(7)
#define TIMER_RB_CMD (BIT(7) | BIT(6))
#define TIMER_LSB_MSB (BIT(4) | BIT(5))
#define TIMER_RB_COUNT_  BIT(5)
#define TIMER_RB_SEL(n)  BIT((n) + 1)


#endif
