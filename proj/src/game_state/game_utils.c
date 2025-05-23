#include "game_utils.h"

Sprite *zero_sprite = NULL;
Sprite *one_sprite = NULL;
Sprite *two_sprite = NULL;
Sprite *three_sprite = NULL;
Sprite *four_sprite = NULL;
Sprite *five_sprite = NULL;
Sprite *six_sprite = NULL;
Sprite *seven_sprite = NULL;
Sprite *eight_sprite = NULL;
Sprite *nine_sprite = NULL;

Sprite *a_sprite = NULL;
Sprite *b_sprite = NULL;
Sprite *c_sprite = NULL;
Sprite *d_sprite = NULL;
Sprite *e_sprite = NULL;
Sprite *f_sprite = NULL;
Sprite *g_sprite = NULL;
Sprite *h_sprite = NULL;
Sprite *i_sprite = NULL;
Sprite *j_sprite = NULL;
Sprite *k_sprite = NULL;
Sprite *l_sprite = NULL;
Sprite *m_sprite = NULL;
Sprite *n_sprite = NULL;
Sprite *o_sprite = NULL;
Sprite *p_sprite = NULL;
Sprite *q_sprite = NULL;
Sprite *r_sprite = NULL;
Sprite *s_sprite = NULL;
Sprite *t_sprite = NULL;
Sprite *u_sprite = NULL;
Sprite *v_sprite = NULL;
Sprite *w_sprite = NULL;
Sprite *x_sprite = NULL;
Sprite *y_sprite = NULL;
Sprite *z_sprite = NULL;
Sprite *space_sprite = NULL;

Sprite *a_uppercase_sprite = NULL;
Sprite *c_uppercase_sprite = NULL;
Sprite *e_uppercase_sprite = NULL;
Sprite *i_uppercase_sprite = NULL;
Sprite *r_uppercase_sprite = NULL;
Sprite *s_uppercase_sprite = NULL;
Sprite *t_uppercase_sprite = NULL;
Sprite *u_uppercase_sprite = NULL;
Sprite *y_uppercase_sprite = NULL;
Sprite *colon_sprite = NULL;
Sprite *hifen_sprite = NULL;

void setup_numbers() {
  zero_sprite = create_sprite((xpm_map_t) zero_xpm);
  one_sprite = create_sprite((xpm_map_t) one_xpm);
  two_sprite = create_sprite((xpm_map_t) two_xpm);
  three_sprite = create_sprite((xpm_map_t) three_xpm);
  four_sprite = create_sprite((xpm_map_t) four_xpm);
  five_sprite = create_sprite((xpm_map_t) five_xpm);
  six_sprite = create_sprite((xpm_map_t) six_xpm);
  seven_sprite = create_sprite((xpm_map_t) seven_xpm);
  eight_sprite = create_sprite((xpm_map_t) eight_xpm);
  nine_sprite = create_sprite((xpm_map_t) nine_xpm);
}

void teardown_numbers() {
  destroy_sprite(zero_sprite);
  destroy_sprite(one_sprite);
  destroy_sprite(two_sprite);
  destroy_sprite(three_sprite);
  destroy_sprite(four_sprite);
  destroy_sprite(five_sprite);
  destroy_sprite(six_sprite);
  destroy_sprite(seven_sprite);
  destroy_sprite(eight_sprite);
  destroy_sprite(nine_sprite);
}

Sprite *get_number_sprite(char digit) {
  switch(digit) {
    case '0': return zero_sprite;
    case '1': return one_sprite;
    case '2': return two_sprite;
    case '3': return three_sprite;
    case '4': return four_sprite;
    case '5': return five_sprite;
    case '6': return six_sprite;
    case '7': return seven_sprite;
    case '8': return eight_sprite;
    case '9': return nine_sprite;
    default:  return NULL;
  }
}

void setup_uppercase_letters() {
  a_uppercase_sprite = create_sprite((xpm_map_t) a_uppercase_xpm);
  c_uppercase_sprite = create_sprite((xpm_map_t) c_uppercase_xpm);
  e_uppercase_sprite = create_sprite((xpm_map_t) e_uppercase_xpm);
  i_uppercase_sprite = create_sprite((xpm_map_t) i_uppercase_xpm);
  r_uppercase_sprite = create_sprite((xpm_map_t) r_uppercase_xpm);
  s_uppercase_sprite = create_sprite((xpm_map_t) s_uppercase_xpm);
  t_uppercase_sprite = create_sprite((xpm_map_t) t_uppercase_xpm);
  u_uppercase_sprite = create_sprite((xpm_map_t) u_uppercase_xpm);
  y_uppercase_sprite = create_sprite((xpm_map_t) y_uppercase_xpm);
  colon_sprite = create_sprite((xpm_map_t) colon_xpm);
  hifen_sprite = create_sprite((xpm_map_t) hifen_xpm);
}

void teardown_uppercase_letters() {
  destroy_sprite(a_uppercase_sprite);
  destroy_sprite(c_uppercase_sprite);
  destroy_sprite(e_uppercase_sprite);
  destroy_sprite(i_uppercase_sprite);
  destroy_sprite(r_uppercase_sprite);
  destroy_sprite(s_uppercase_sprite);
  destroy_sprite(t_uppercase_sprite);
  destroy_sprite(u_uppercase_sprite);
  destroy_sprite(y_uppercase_sprite);
  destroy_sprite(colon_sprite);
  destroy_sprite(hifen_sprite);
}

Sprite *get_uppercase_letter_sprite(char letter) {
  switch(letter) {
    case 'A': return a_uppercase_sprite;
    case 'C': return c_uppercase_sprite;
    case 'E': return e_uppercase_sprite;
    case 'I': return i_uppercase_sprite;
    case 'R': return r_uppercase_sprite;
    case 'S': return s_uppercase_sprite;
    case 'T': return t_uppercase_sprite;
    case 'U': return u_uppercase_sprite;
    case 'Y': return y_uppercase_sprite;
    case ':': return colon_sprite;
    case '-': return hifen_sprite;
    default:  return NULL;
  }
}
