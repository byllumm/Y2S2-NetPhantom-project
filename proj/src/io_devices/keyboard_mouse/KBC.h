/**
 * @file kbc.h
 * @brief Interface de comunicação com o Keyboard Controller (KBC - i8042).
 */
#ifndef _KBC_H_
#define _KBC_H_

#include <lcom/lcf.h>
#include "i8042.h"

/**
 * @brief Lê o byte de do status do keyboard controller
 * @param status Pointer para onde vai ser guardado o byte do status do keyboard controller 
 * @return 0 em caso de sucesso ou valor diferente de 0 se falhar
 */
int (read_KBC_status)(uint8_t *status);

/**
 * @brief Lê um byte do output buffer do keyboard controller
 * @param port De onde se vai ler
 * @param output Pointer para onde o byte do output buffer vai ser guardado
 * @param mouse Indica se é o mouse ou o keyboard
 * @return 0 em caso de sucesso. 1 se falhar ao ler o status. 1 se falhar a ler o output ou se detetar timeout ou parity.1 se falhar a ler o mouse ou keyboard output por não ser a fonte esperada ou se ao final das 10 tentativas o output buffer estiver sempre vazio.
 */
int (read_KBC_output)(uint8_t port, uint8_t *output, uint8_t mouse);

/**
 * @brief Escreve um command byte para o keyboard controller
 * @param port Para onde o command vai ser escrito
 * @param command_byte É o que é enviado para o keyboard controller
 * @return 0 em caso de sucesso ou 1 se falhar ao ler o status ou a escrever ou se ao fim das 10 tentativas o buffer estiver sempre cheio.
 */
int (write_KBC_command)(uint8_t port, uint8_t command_byte);

#endif
