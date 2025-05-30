<<<<<<< HEAD

/**
 * @file rtc.h
 * @brief Interface para comunicação com o RTC (Relógio de Tempo Real)
 *
 * Este ficheiro contém as definições de estruturas e funções para ler e manipular
 * a data e hora do RTC, bem como funções para conversão da hora
 */

=======
/**
 * @file rtc.h
 * @brief Interface para leitura do relógio de tempo real (RTC) do sistema.
 */
>>>>>>> 33dda69ff4e1788c5976b3e4cecd62f84c588cb5
#ifndef _RTC_H_
#define _RTC_H_

#include <minix/sysutil.h>
#include <stdint.h>

/**
<<<<<<< HEAD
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
=======
 * @brief Estrutura que guarda a informação de data e hora lida do RTC.
 */
typedef struct {
    uint8_t hours;   /**< Horas */
    uint8_t minutes; /**< Minutos */
    uint8_t seconds; /**< Segundos */
    uint8_t day;     /**< Dia do mês */
    uint8_t month;   /**< Mês */
    uint8_t year;    /**< Ano (últimos dois dígitos) */
} rtc_time_t;

/**
 * @brief Converte um valor em BCD para binário. RTC retorna valores em formato BCD, esta função converte para um inteiro binário normal.
 * @param val Valor em BCD a converter.
 * @return Valor convertido em binário.
 */
uint8_t bcd_to_bin(uint8_t val);
>>>>>>> 33dda69ff4e1788c5976b3e4cecd62f84c588cb5

/**
 * @brief Lê um registo do RTC. Realiza a comunicação com o RTC para obter o valor do registo indicado.
 * @param reg Número do registo a ler.
 * @return Valor do registo.
 */
uint8_t rtc_read_reg(uint8_t reg);

/**
 * @brief Espera até que o RTC esteja pronto para uma leitura válida. Verifica o bit UIP (Update In Progress) para garantir que não está a atualizar a hora enquanto é feita a leitura.
 */
void wait_valid_rtc();

/**
 * @brief Lê a data e hora atuais do RTC. Esta função bloqueia até que o RTC esteja estável e faz a leitura de todos os valores principais, convertendo de BCD para binário.
 * @param time Pointer para uma estrutura `rtc_time_t` onde os valores serão armazenados.
 * @return 0 em caso de sucesso, 1 se o ponteiro for NULL.
 */
int rtc_read(rtc_time_t *time);

#endif
