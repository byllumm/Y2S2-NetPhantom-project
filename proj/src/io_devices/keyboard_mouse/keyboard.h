#ifndef _KEYBOARD_H_
#define _KEYBOARD_H_

#include <lcom/lcf.h>
#include <stdint.h>

extern uint8_t scancode;

/**
 * 
 * @brief subscreve interrupções do teclado
 * @param bit_no é um pointer que se vai guardar o bit mask da interrupçao
 * @return 0 em caso de sucesso e 1 no caso de bit_no nao ser válido ou se falhar ao subscrever ao IRQ do teclado
 * 
 */

int (keyboard_subscribe_int)(uint8_t *bit_no);

/**
 * 
 * @brief cancela a subscrição da interrupção
 * @return 0 em caso de sucesso e 1 se a remoção da interrupção falhar
 * 
 */

int (keyboard_unsubscribe_int)();

/**
 * 
 * @brief é o handler das interrupçoes(interrupt handler) do keyboard controller
 * 
 */

void (kbc_ih)();

#endif
