/**
 * @file keyboard.h
 * @brief Interface para o controlo do teclado via interrupções (IRQ1).
 */
#ifndef _KEYBOARD_H_
#define _KEYBOARD_H_

#include <lcom/lcf.h>
#include <stdint.h>


/**
 * @brief Scancode lido durante a interrupção do teclado.
 */
extern uint8_t scancode;

/**
 * @brief Subscreve as interrupções do teclado (IRQ1). O bit correspondente à interrupção é guardado no parâmetro `bit_no`.
 * @param bit_no Pointer para onde será guardado o número do bit a ser usado no mask de interrupções.
 * @return Retorna 0 em caso de sucesso, ou 1 se `bit_no` for inválido ou se a subscrição falhar.
 */
int (keyboard_subscribe_int)(uint8_t *bit_no);

/**
 * @brief Cancela a subscrição das interrupções do teclado. Esta função remove a política de interrupção previamente definida com `keyboard_subscribe_int()`.
 * @return Retorna 0 em caso de sucesso, ou 1 se a remoção da subscrição falhar.
 */
int (keyboard_unsubscribe_int)();

/**
 * @brief Handler da interrupção do teclado (IRQ1).
 * Esta função é chamada automaticamente sempre que ocorre uma interrupção do teclado.
 * Lê o scancode do teclado se não existirem erros de paridade ou timeout, lida apenas com scancodes de 1 byte.
 */
void (kbc_ih)();

#endif
