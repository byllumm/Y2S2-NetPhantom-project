/**
 * @file game_utils.h
 * @brief Header file com funções que auxiliam na execução do jogo em modo ativo.
 */
#ifndef _GAME_UTILS_H_
#define _GAME_UTILS_H_

#include <lcom/lcf.h>
#include "../view/sprite.h"
#include "../view/colors.h"
#include "node.h"
#include "../xpm/numbers/zero.xpm"
#include "../xpm/numbers/one.xpm"
#include "../xpm/numbers/two.xpm"
#include "../xpm/numbers/three.xpm"
#include "../xpm/numbers/four.xpm"
#include "../xpm/numbers/five.xpm"
#include "../xpm/numbers/six.xpm"
#include "../xpm/numbers/seven.xpm"
#include "../xpm/numbers/eight.xpm"
#include "../xpm/numbers/nine.xpm"
#include "../xpm/letters/lowercase/a.xpm"
#include "../xpm/letters/lowercase/b.xpm"
#include "../xpm/letters/lowercase/c.xpm"
#include "../xpm/letters/lowercase/d.xpm"
#include "../xpm/letters/lowercase/e.xpm"
#include "../xpm/letters/lowercase/f.xpm"
#include "../xpm/letters/lowercase/g.xpm"
#include "../xpm/letters/lowercase/h.xpm"
#include "../xpm/letters/lowercase/i.xpm"
#include "../xpm/letters/lowercase/j.xpm"
#include "../xpm/letters/lowercase/k.xpm"
#include "../xpm/letters/lowercase/l.xpm"
#include "../xpm/letters/lowercase/m.xpm"
#include "../xpm/letters/lowercase/n.xpm"
#include "../xpm/letters/lowercase/o.xpm"
#include "../xpm/letters/lowercase/p.xpm"
#include "../xpm/letters/lowercase/q.xpm"
#include "../xpm/letters/lowercase/r.xpm"
#include "../xpm/letters/lowercase/s.xpm"
#include "../xpm/letters/lowercase/t.xpm"
#include "../xpm/letters/lowercase/u.xpm"
#include "../xpm/letters/lowercase/v.xpm"
#include "../xpm/letters/lowercase/w.xpm"
#include "../xpm/letters/lowercase/x.xpm"
#include "../xpm/letters/lowercase/y.xpm"
#include "../xpm/letters/lowercase/z.xpm"
#include "../xpm/letters/uppercase/a_uppercase.xpm"
#include "../xpm/letters/uppercase/c_uppercase.xpm"
#include "../xpm/letters/uppercase/e_uppercase.xpm"
#include "../xpm/letters/uppercase/i_uppercase.xpm"
#include "../xpm/letters/uppercase/r_uppercase.xpm"
#include "../xpm/letters/uppercase/s_uppercase.xpm"
#include "../xpm/letters/uppercase/t_uppercase.xpm"
#include "../xpm/letters/uppercase/u_uppercase.xpm"
#include "../xpm/letters/uppercase/y_uppercase.xpm"
#include "../xpm/symbols/space.xpm"
#include "../xpm/symbols/colon.xpm"
#include "../xpm/symbols/hifen.xpm"
#include "../xpm/symbols/arrow.xpm"

/** @brief Sprites for digits 0-9 */
extern Sprite *zero_sprite;
extern Sprite *one_sprite;
extern Sprite *two_sprite;
extern Sprite *three_sprite;
extern Sprite *four_sprite;
extern Sprite *five_sprite;
extern Sprite *six_sprite;
extern Sprite *seven_sprite;
extern Sprite *eight_sprite;
extern Sprite *nine_sprite;

/** @brief Sprites for lowercase letters a-z */
extern Sprite *a_sprite;
extern Sprite *b_sprite;
extern Sprite *c_sprite;
extern Sprite *d_sprite;
extern Sprite *e_sprite;
extern Sprite *f_sprite;
extern Sprite *g_sprite;
extern Sprite *h_sprite;
extern Sprite *i_sprite;
extern Sprite *j_sprite;
extern Sprite *k_sprite;
extern Sprite *l_sprite;
extern Sprite *m_sprite;
extern Sprite *n_sprite;
extern Sprite *o_sprite;
extern Sprite *p_sprite;
extern Sprite *q_sprite;
extern Sprite *r_sprite;
extern Sprite *s_sprite;
extern Sprite *t_sprite;
extern Sprite *u_sprite;
extern Sprite *v_sprite;
extern Sprite *w_sprite;
extern Sprite *x_sprite;
extern Sprite *y_sprite;
extern Sprite *z_sprite;

/** @brief Special symbol sprites */
extern Sprite *space_sprite;
extern Sprite *arrow_sprite;
extern Sprite *colon_sprite;
extern Sprite *hifen_sprite;

/** @brief Sprites for uppercase letters */
extern Sprite *a_uppercase_sprite;
extern Sprite *c_uppercase_sprite;
extern Sprite *e_uppercase_sprite;
extern Sprite *i_uppercase_sprite;
extern Sprite *r_uppercase_sprite;
extern Sprite *s_uppercase_sprite;
extern Sprite *t_uppercase_sprite;
extern Sprite *u_uppercase_sprite;
extern Sprite *y_uppercase_sprite;

/**
 * @brief Inicializa os sprites 0 ao 9
 */
void setup_numbers();

/**
 * @brief Destrói os sprites 0 a 9
 */
void teardown_numbers();

/**
 * @brief Devolve um pointer para o sprite indicado pelo digit ou símbolo usado no display de tempo
 * @param digit Número ou símbolo que é usado para se saber que sprite é preciso
 * @return 0 pointer para o sprite em caso de sucesso e NULL caso o digit não faça parte das suas opções
 */
Sprite *get_number_sprite(char digit);

/**
 * @brief Inicializa os sprites das letras maíusculas, dos dois pontos e do hífen
 */
void setup_uppercase_letters();

/**
 * @brief destrói os sprites das letras maíusculas, dos dois pontos e do hífen
 */
void teardown_uppercase_letters();

/**
 * @brief Devolve um pointer para o sprite indicado pela letter ou espaço ou arrow
 * @param letter Letra ou símbolo que é usada para saber que sprite é preciso
 * @return Pointer para o sprite em caso de sucesso e NULL caso letter não faça parte das suas opções
 */
Sprite *get_uppercase_letter_sprite(char letter);

/**
 * @brief Inicializa os sprites para as letras minúsculas, espaço e seta
 */
void setup_letters();

/**
 * @brief Destrói os sprites das letras minúsculas, espaço e seta
 */
void teardown_letters();

/**
 * @brief Devolve um pointer para os sprites das letras minúsculas, espaço e seta
 * @param letter Letra ou símbolo usado para saber que sprite é preciso
 * @return Pointer para o sprite em caso de sucesso e NULL caso não letter não faça parte das suas opções
 */
Sprite *get_letter_sprite(char letter);

/**
 * @brief Transforma scandcode do teclado para ASCII
 * @param scancode Código proveniente do teclado
 * @return O char em ASCII em caso de sucesso e 0 se o scandcode não fizer parte das suas opções
 */
char scancode_to_char(uint8_t scancode);

/**
 * @brief Devolve a cor do node conforme o seu estado
 * @param node Pointer para o node que queremos saber a cor
 * @return Cor em caso de sucesso e cinzento se node não apontar para nenhum dos tipos de nodes definidos em node.h
 */
uint32_t get_node_color(Node *node);

#endif
