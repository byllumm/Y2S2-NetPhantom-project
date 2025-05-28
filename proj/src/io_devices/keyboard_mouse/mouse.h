#ifndef _MOUSE_H_
#define _MOUSE_H_

#include <lcom/lcf.h>
#include <stdint.h>
#include "i8042.h"
#include "KBC.h"
#include "../videocard/graphics.h"

typedef struct {
  uint8_t right_button;
  uint8_t left_button;
  int16_t x;
  int16_t y;
} MouseInfo;

extern MouseInfo mouse_info;
extern uint8_t byte_index;

/**
 * 
 * @brief subscreve interrupções do rato
 * @param bit_no é um pointer que se vai guardar o bit mask da interrupçao
 * @return 0 em caso de sucesso e 1 no caso de bit_no nao ser válido ou se falhar ao subscrever ao IRQ do rato
 * 
 */
int (mouse_subscribe_int)(uint8_t *bit_no);

/**
 * 
 * @brief cancela a subscrição da interrupção
 * @return 0 em caso de sucesso e 1 se a remoção da interrupção falhar
 * 
 */

int (mouse_unsubscribe_int)();

/**
 * 
 * @brief é o handler das interrupçoes(interrupt handler) do rato
 * 
 */

void (mouse_ih)();

/**
 * 
 * @brief sincroniza com o inicio de um 3-byte packet
 * 
 */

void (mouse_sync_bytes)();

/**
 * 
 * @brief faz update da posiçao e de que botao esta a ser usado do rato
 * 
 */

void (mouse_sync_info)();

/**
 * 
 * @brief manda um comando para o rato, pelo keyboard controller
 * @param command é o comando que queremos mandar para o rato
 * @return 0 em caso de sucesso e 1 se a resposta for diferente de ACK após 10 tentativas ou se falhar a enviar o comando WRITE_BYTE_MOUSE para o controlador 
 * ou se falhar a escrever um comando para o KBC_OUT_BUF ou falha a ler a resposta do rato
 * 
 */

int (mouse_write)(uint8_t command);

#endif
