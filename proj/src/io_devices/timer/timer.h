/**
 * @file timer.h
 * @brief Interface para manipulação do timer 8254 do sistema.
 */
#ifndef _TIMER_H_
#define _TIMER_H_

#include <lcom/lcf.h>
#include <lcom/timer.h>
#include <stdint.h>
#include "i8254.h"

extern int timer_counter;

/**
 * @brief Subscreve interrupções do timer. Regista a interrupção do timer0 no sistema.
 * @param bit_no Pointer para guardar o bit mask da interrupção.
 * @return 0 em caso de sucesso, 1 se bit_no for NULL ou falhar a subscrição.
 */
int (timer_subscribe_int)(uint8_t *bit_no);

/**
 * @brief Cancela a subscrição da interrupção do timer. Remove a subscrição anteriormente registada da interrupção do timer0.
 * @return 0 em caso de sucesso, 1 se a remoção da interrupção falhar.
 */
int (timer_unsubscribe_int)();


/**
 * @brief Handler das interrupções do timer. Incrementa o contador global de interrupções do timer.
 */
void (timer_int_handler)();

/**
 * @brief Consulta a configuração atual do timer. Envia o comando Read-Back para o timer selecionado e lê o byte de status.
 * @param timer Número do timer (0, 1 ou 2).
 * @param st Pointer para guardar o byte de status lido.
 * @return 0 em caso de sucesso, 1 se timer inválido, st NULL, falha no envio ou leitura.
 */
int (timer_get_conf)(uint8_t timer, uint8_t *st);

/**
 * @brief Define a frequência do timer. Calcula o divisor necessário para a frequência desejada e reconfigura o timer selecionado para essa frequência.
 * @param timer Número do timer (0, 1 ou 2).
 * @param freq Frequência desejada (Hz).
 * @return 0 em caso de sucesso, 1 se parâmetros inválidos ou falha na configuração.
 */
int (timer_set_frequency)(uint8_t timer, uint32_t freq);

#endif
