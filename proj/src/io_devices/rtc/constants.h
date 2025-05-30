/**
 * @file constants.h
 * @brief Definições de constantes para comunicação com o RTC (Relógio de Tempo Real).
 *
 * Este ficheiro contém as constantes necessárias para aceder aos registos e interrupções do RTC.
 */

#ifndef _CONSTANTS_H_
#define _CONSTANTS_H_

#define RTC_IRQ       8
/** @brief registo de endereço */
#define RTC_ADDR_REG  0x70

/** @brief Registo dos dados */
#define RTC_DATA_REG  0x71

/** @brief Endereços dos registos do RTC */
#define RTC_SECONDS     0x00
#define RTC_MINUTES     0x02
#define RTC_HOURS       0x04
#define RTC_DAY         0x07
#define RTC_MONTH       0x08
#define RTC_YEAR        0x09
#define RTC_REG_A       0x0A
#define RTC_REG_B       0x0B

/** @brief Bit que indica atualização em progresso no RTC */
#define RTC_UIP         BIT(7)

#endif
