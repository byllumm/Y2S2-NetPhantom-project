
/**
 * @file rtc.h
 * @brief Interface para comunicação com o RTC (Relógio de Tempo Real)
 *
 * Este ficheiro contém as definições de estruturas e funções para ler e manipular
 * a data e hora do RTC, bem como funções para conversão da hora
 */

#ifndef _RTC_H_
#define _RTC_H_

#include <minix/sysutil.h>
#include <stdint.h>

/**
 * @struct rtc_info
 * @brief Estrutura para armazenar informações do RTC em BCD
 */
typedef struct {
  uint8_t seconds;
  uint8_t minutes;
  uint8_t hours;
  uint8_t day;
  uint8_t month;
  uint8_t year;
} rtc_info;

/**
 * @struct rtc_time_t
 * @brief Estrutura para armazenar a data e hora do RTC em  binário
 */

typedef struct {
    uint8_t hours;
    uint8_t minutes;
    uint8_t seconds;
    uint8_t day;
    uint8_t month;
    uint8_t year;
} rtc_time_t;

/**
 * @brief Converte um valor BCD para binário
 * @param val Valor em BCD
 * @return Valor convertido já em binário
 */
uint8_t bcd_to_bin(uint8_t val);

/**
 * @brief Lê um registo do RTC
 * @param reg Endereço do registo a ler
 * @return Valor lido do registo
 */

uint8_t rtc_read_reg(uint8_t reg);

/**
 * @brief Aguarda até que o RTC esteja pronto para leitura
 */
void wait_valid_rtc();

/**
 * @brief Lê a data e hora atual do RTC
 * @param time Pointer para a estrutura onde vai ser armazenada a data e hora
 * @return 0 em caso de sucesso, valor negativo em caso de erro
 */
int rtc_read(rtc_time_t *time);


#endif
