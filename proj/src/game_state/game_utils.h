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
#include "../xpm/letters/a.xpm"
#include "../xpm/letters/b.xpm"
#include "../xpm/letters/c.xpm"
#include "../xpm/letters/d.xpm"
#include "../xpm/letters/e.xpm"
#include "../xpm/letters/f.xpm"
#include "../xpm/letters/g.xpm"
#include "../xpm/letters/h.xpm"
#include "../xpm/letters/i.xpm"
#include "../xpm/letters/j.xpm"
#include "../xpm/letters/k.xpm"
#include "../xpm/letters/l.xpm"
#include "../xpm/letters/m.xpm"
#include "../xpm/letters/n.xpm"
#include "../xpm/letters/o.xpm"
#include "../xpm/letters/p.xpm"
#include "../xpm/letters/q.xpm"
#include "../xpm/letters/r.xpm"
#include "../xpm/letters/s.xpm"
#include "../xpm/letters/t.xpm"
#include "../xpm/letters/u.xpm"
#include "../xpm/letters/v.xpm"
#include "../xpm/letters/w.xpm"
#include "../xpm/letters/x.xpm"
#include "../xpm/letters/y.xpm"
#include "../xpm/letters/z.xpm"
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
extern Sprite *space_sprite;

extern Sprite *a_uppercase_sprite;
extern Sprite *c_uppercase_sprite;
extern Sprite *e_uppercase_sprite;
extern Sprite *i_uppercase_sprite;
extern Sprite *r_uppercase_sprite;
extern Sprite *s_uppercase_sprite;
extern Sprite *t_uppercase_sprite;
extern Sprite *u_uppercase_sprite;
extern Sprite *y_uppercase_sprite;
extern Sprite *colon_sprite;
extern Sprite *hifen_sprite;

void setup_numbers();
void teardown_numbers();
Sprite *get_number_sprite(char digit);

void setup_uppercase_letters();
void teardown_uppercase_letters();
Sprite *get_uppercase_letter_sprite(char letter);

void setup_letters();
void teardown_letters();
Sprite *get_letter_sprite(char letter);

char scancode_to_char(uint8_t scancode);

uint32_t get_node_color(Node *node);

#endif
