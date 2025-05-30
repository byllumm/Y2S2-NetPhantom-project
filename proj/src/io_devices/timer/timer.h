#ifndef _TIMER_H_
#define _TIMER_H_

#include <lcom/lcf.h>
#include <lcom/timer.h>
#include <stdint.h>
#include "i8254.h"

extern int timer_counter;

/**
 * 
 * @brief subscreve interrupções do timer
 * @param bit_no é um pointer que se vai guardar o bit mask da interrupçao
 * @return 0 em caso de sucesso ou 1 no caso do bit_no não ser válido ou se falhar ao subscrever ao IRQ do timer0
 * 
 */

int (timer_subscribe_int)(uint8_t *bit_no);

/**
 * 
 * @brief cancela a subscrição da interrupção
 * @return 0 em caso de sucesso ou 1 no caso da remoção da interrupção falhar
 * 
 */

int (timer_unsubscribe_int)();

/**
 * 
 * @brief é o handler das interrupções do timer
 * 
 */

void (timer_int_handler)();

/**
 * 
 * @brief consultamos a configuração do timer
 * @param timer indica qual dos 3 timers é(0,1,2)
 * @param st pointer onde o byte de status vai ser guardado
 * @return 0 em caso de sucesso(se o util_sys_inb tiver sucesso) ou 1 se timer for maior que 2 ou se o envio do read back falhar ou se o
 * util_sys_inb não obtiver sucesso
 * 
 */

int (timer_get_conf)(uint8_t timer, uint8_t *st);

/**
 * 
 * @brief coloca a frequencia do timer para a frequencia dada
 * @param timer indica qual dos 3 timers vai ser usado
 * @param freq é a frequencia que vai ser usada para o colocar no timer
 * @return 0 em caso de sucesso e 1 se os parametros forem inválidos ou se não consegue consultar a configuração do timer
 * 
 */

int (timer_set_frequency)(uint8_t timer, uint32_t freq);

#endif
