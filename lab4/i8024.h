#ifndef _I8042_H_
#define _I8042_H_

#define IRQ12 12
#define IRQ0 0

#define KBC_STATUS_REG 0x64
#define KBC_CMD_REG 0x64
#define KBC_OUT_BUF 0x60

#define KBC_STATUS_OUT_BUF BIT(0)
#define KBC_STATUS_IN_BUF BIT(1)
#define KBC_TIMEOUT_ERROR BIT(6)
#define KBC_PARITY_ERROR BIT(7)

#define DELAY_US 20000

#define ENABLE_CMD 0xF4
#define DISABLE_CMD 0xF5
#define MOUSE_REQUEST 0xD4

#define ACK 0xFA    

#endif
