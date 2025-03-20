#ifndef _LCOM_I8254_H_
#define _LCOM_I8254_H_

#include <lcom/lcf.h>

#define KBC_STATUS_REG 0X64
#define KBC_CMD_REG 0x64
#define KBC_OUT_BUF 0x60
#define KBC_CMD_ARG 0x60
#define WRITE_KBC_CMD_BYTE 0x60

#define KBC_STATUS_OUT_BUF BIT(0)
#define KBC_STATUS_IN_BUF BIT(1)
#define KBC_STATUS_AUX BIT(5)
#define KBC_STATUS_RECEIVE_TIMEOUT BIT(6)
#define KBC_STATUS_PARITY BIT(7)

#define TWO_BYTE_CODE 0xE0

#define ESC_BREAK 0x81

#define DELAY_US 20000
#define READ_KBC_CMD_BYTE 0x20

#endif
