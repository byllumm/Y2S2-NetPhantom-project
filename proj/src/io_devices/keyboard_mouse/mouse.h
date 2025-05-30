/**
 * @file mouse.h
 * @brief Interface para controlo e leitura de eventos do rato através de interrupções (IRQ12).
 */
#ifndef _MOUSE_H_
#define _MOUSE_H_

#include <lcom/lcf.h>
#include <stdint.h>
#include "i8042.h"
#include "KBC.h"
#include "../videocard/graphics.h"

/**
 * @brief Estrutura que contém o estado atual do rato.
 */
typedef struct {
  uint8_t right_button; /**< Indica se o botão direito está pressionado (1) ou não (0). */
  uint8_t left_button;  /**< Indica se o botão esquerdo está pressionado (1) ou não (0). */
  int16_t x;            /**< Coordenada X do rato no ecrã. */
  int16_t y;            /**< Coordenada Y do rato no ecrã. */
} MouseInfo;

/**
 * @brief Estado atual do rato, incluindo posição e botões.
 */
extern MouseInfo mouse_info;

/**
 * @brief Índice atual de leitura de bytes de o packet do rato.
 */
extern uint8_t byte_index;

/**
 * @brief Subscreve as interrupções do rato (IRQ12). Configura o sistema para receber eventos do rato e guardar o número do bit de interrupção no parâmetro fornecido.
 * @param bit_no Pointer para onde será guardado o número do bit correspondente à interrupção.
 * @return 0 em caso de sucesso, 1 em caso de erro (bit_no inválido ou falha na subscrição).
 */
int (mouse_subscribe_int)(uint8_t *bit_no);

/**
 * @brief Cancela a subscrição das interrupções do rato. Remove a política de interrupção previamente definida por `mouse_subscribe_int()`.
 * @return 0 em caso de sucesso, 1 se a operação falhar.
 */
int (mouse_unsubscribe_int)();


/**
 * @brief Handler da interrupção do rato. Lê um byte do output buffer do KBC e armazena-o temporariamente.
 * O byte é guardado na variável interna `current_byte`.
 */
void (mouse_ih)();

/**
 * @brief Garante a sincronização correta com o início de um packet de 3 bytes. Apenas sincroniza se o primeiro byte tiver o bit 3 ativo.
 */
void (mouse_sync_bytes)();

/**
 * @brief Atualiza o estado do rato com base nos últimos 3 bytes lidos. Interpreta os bytes lidos e atualiza as posições `x` e `y` do rato, bem como o estado dos botões direito e esquerdo.
 */
void (mouse_sync_info)();

/**
 * @brief Envia um comando para o rato através do KBC. O comando é enviado usando o protocolo. Tenta enviar até 10 vezes se não receber um `ACK`.
 * @param command Comando a enviar para o rato.
 * @return 0 em caso de sucesso (recebido ACK), 1 em caso de falha (timeout, erro ou resposta diferente de ACK).
 */
int (mouse_write)(uint8_t command);

#endif
