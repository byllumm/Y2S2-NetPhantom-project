#ifndef _KBC_H_
#define _KBC_H_

#include <lcom/lcf.h>
#include "i8042.h"

/**
 * 
 * @brief lê o byte de do status do keyboard controller
 * @param status pointer para onde vai ser guardado o byte do status do keyboard controller 
 * @return 0 em caso de sucesso ou valor diferente de 0 se falhar
 * 
 */

int (read_KBC_status)(uint8_t *status);

/**
 * 
 * @brief lê um byte do output buffer do keyboard controller
 * @param port de onde se vai ler
 * @param output pointer para onde o byte do output buffer vai ser guardado
 * @param mouse indica se é o mouse ou o keyboard«
 * @return 0 em caso de sucesso. 1 se falhar ao ler o status. 1 se falhar a ler o output ou se detetar timeout ou parity.1 se
 * falhar a ler o mouse ou keyboard output por nao ser a fonte esperada ou se ao final das 10 tentativas o output buffer estiver
 *  sempre vazio
 * 
 */

int (read_KBC_output)(uint8_t port, uint8_t *output, uint8_t mouse);

/**
 * 
 * @brief escreve um command byte para o keyboard controller
 * @param port para onde o command vai ser escrito
 * @param command_byte é o que é enviado para o keyboard controller
 * @return 0 em caso de sucesso ou 1 se falhar ao ler o status ou a escrever ou se ao fim das 10 tentativas o buffer estiver sempre cheio
 * 
 */

int (write_KBC_command)(uint8_t port, uint8_t command_byte);

#endif
