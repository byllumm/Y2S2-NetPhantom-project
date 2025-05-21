#ifndef _I8254_H_
#define _I8254_H_

#include <lcom/lcf.h>

/** @defgroup i8254 i8254
 * @{
 * 
 * Constants for programming the Intel 8254 Timer
 */

#define TIMER_FREQ  1193182 /** @brief  Clock frequency for timer in PC (in Hz) */
#define TIMER0_IRQ  0       /** @brief IRQ line for Timer 0 */

/* I/O port addresses */

#define TIMER_0    0x40 /** @brief Timer 0 count register port */
#define TIMER_1    0x41 /** @brief Timer 1 count register port */
#define TIMER_2    0x42 /** @brief Timer 2 count register port */
#define TIMER_CTRL 0X43 /** @brief Timer control register port */

/* Timer control */

/* Timer selection: bits 7 and 6 */

#define TIMER_SEL0   0x00              /** @brief Control word for Timer 0 */
#define TIMER_SEL1   BIT(6)            /** @brief Control word for Timer 1 */
#define TIMER_SEL2   BIT(7)            /** @brief Control word for Timer 2 */
#define TIMER_RB_CMD (BIT(6) | BIT(7)) /** @brief Read-Back Command */

/* Initialization mode: bits 5 and 4 */

#define TIMER_LSB     BIT(4)                  /** @brief Initialize counter LSB only */
#define TIMER_MSB     BIT(5)                  /** @brief Initialize counter MSB only */
#define TIMER_LSB_MSB (TIMER_LSB | TIMER_MSB) /** @brief Initialized LSB followed by the MSB */

/* Operating mode: bits 3, 2 and 1 */

#define TIMER_SQR_WAVE (BIT(1) | BIT(2)) /** @brief Mode 3: Square wave generator */
#define TIMER_RATE_GEN BIT(2)            /** @brief Mode 2: Rate generator */

/* Counting base: bit 0 */

#define TIMER_BCD 0x01  /** @brief Count in BCD */
#define TIMER_BIN 0x00  /** @brief Count in binary */

/* Read-Back Command Format */

#define TIMER_RB_COUNT_  BIT(5)       /** @brief Read counter value */
#define TIMER_RB_STATUS_ BIT(4)       /** @brief Read operating mode of timer */
#define TIMER_RB_SEL(n)  BIT((n) + 1) /** @brief Select timer to read from */

/**@} */

#endif
