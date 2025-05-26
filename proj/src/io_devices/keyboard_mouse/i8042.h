#ifndef _I8042_H_
#define _I8042_H_

#define KBD_IRQ 1
#define MOUSE_IRQ 12

#define KBC_STATUS_REG 0x64
#define KBC_OUT_BUF    0x60
#define KBC_CMD_REG    0x64

#define KBC_FULL_OUT_BUF BIT(0)
#define KBC_FULL_IN_BUF  BIT(1)
#define KBC_STATUS_AUX   BIT(5)
#define KBC_TIMEOUT_ERR  BIT(6)
#define KBC_PARITY_ERR    BIT(7)

#define READ_KBC_CMD  0x20
#define WRITE_KBC_CMD 0x60

#define TWO_BYTE_CODE 0xE0
#define ESC_BREAK     0x81
#define MAKE_CODE     BIT(7)

#define MOUSE_LB            BIT(0)
#define MOUSE_RB            BIT(1)
#define MOUSE_MB            BIT(2)
#define MOUSE_X_MSB         BIT(4)
#define MOUSE_Y_MSB         BIT(5)
#define MOUSE_X_OVERFLOW    BIT(6)
#define MOUSE_Y_OVERFLOW    BIT(7)

#define DISABLE_DATA_REPORT 0xF5
#define ENABLE_DATA_REPORT  0xF4
#define ENABLE_STREAM_MODE  0xEA
#define MOUSE_READ_DATA     0xEB
#define WRITE_BYTE_MOUSE    0xD4

#define ACK  0xFA    
#define NACK 0xFE

#define DELAY_US 20000

#define PRESS_CODE        0x80
#define BACKSPACE_RELEASE 0x8E
#define ENTER_PRESS       0x1C     

#endif
