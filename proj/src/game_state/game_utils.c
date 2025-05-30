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
Sprite *arrow_sprite = NULL;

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
    case ':': return colon_sprite;
    case '-': return hifen_sprite;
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

void setup_letters() {
  a_sprite = create_sprite((xpm_map_t) a_xpm);
  b_sprite = create_sprite((xpm_map_t) b_xpm);
  c_sprite = create_sprite((xpm_map_t) c_xpm);
  d_sprite = create_sprite((xpm_map_t) d_xpm);
  e_sprite = create_sprite((xpm_map_t) e_xpm);
  f_sprite = create_sprite((xpm_map_t) f_xpm);
  g_sprite = create_sprite((xpm_map_t) g_xpm);
  h_sprite = create_sprite((xpm_map_t) h_xpm);
  i_sprite = create_sprite((xpm_map_t) i_xpm);
  j_sprite = create_sprite((xpm_map_t) j_xpm);
  k_sprite = create_sprite((xpm_map_t) k_xpm);
  l_sprite = create_sprite((xpm_map_t) l_xpm);
  m_sprite = create_sprite((xpm_map_t) m_xpm);
  n_sprite = create_sprite((xpm_map_t) n_xpm);
  o_sprite = create_sprite((xpm_map_t) o_xpm);
  p_sprite = create_sprite((xpm_map_t) p_xpm);
  q_sprite = create_sprite((xpm_map_t) q_xpm);
  r_sprite = create_sprite((xpm_map_t) r_xpm);
  s_sprite = create_sprite((xpm_map_t) s_xpm);
  t_sprite = create_sprite((xpm_map_t) t_xpm);
  u_sprite = create_sprite((xpm_map_t) u_xpm);
  v_sprite = create_sprite((xpm_map_t) v_xpm);
  w_sprite = create_sprite((xpm_map_t) w_xpm);
  x_sprite = create_sprite((xpm_map_t) x_xpm);
  y_sprite = create_sprite((xpm_map_t) y_xpm);
  z_sprite = create_sprite((xpm_map_t) z_xpm);
  space_sprite = create_sprite((xpm_map_t) space_xpm);
  arrow_sprite = create_sprite((xpm_map_t) arrow_xpm);
}

void teardown_letters() {
  destroy_sprite(a_sprite);
  destroy_sprite(b_sprite);
  destroy_sprite(c_sprite);
  destroy_sprite(d_sprite);
  destroy_sprite(e_sprite);
  destroy_sprite(f_sprite);
  destroy_sprite(g_sprite);
  destroy_sprite(h_sprite);
  destroy_sprite(i_sprite);
  destroy_sprite(j_sprite);
  destroy_sprite(k_sprite);
  destroy_sprite(l_sprite);
  destroy_sprite(m_sprite);
  destroy_sprite(n_sprite);
  destroy_sprite(o_sprite);
  destroy_sprite(p_sprite);
  destroy_sprite(q_sprite);
  destroy_sprite(r_sprite);
  destroy_sprite(s_sprite);
  destroy_sprite(t_sprite);
  destroy_sprite(u_sprite);
  destroy_sprite(v_sprite);
  destroy_sprite(w_sprite);
  destroy_sprite(x_sprite);
  destroy_sprite(y_sprite);
  destroy_sprite(z_sprite);
  destroy_sprite(space_sprite);
  destroy_sprite(arrow_sprite);
}

Sprite *get_letter_sprite(char letter) {
  switch(letter) {

    case 'a': return a_sprite;
    case 'b': return b_sprite;
    case 'c': return c_sprite;

    case 'd': return d_sprite;
    case 'e': return e_sprite;
    case 'f': return f_sprite;

    case 'g': return g_sprite;
    case 'h': return h_sprite;
    case 'i': return i_sprite;

    case 'j': return j_sprite;
    case 'k': return k_sprite;
    case 'l': return l_sprite;

    case 'm': return m_sprite;
    case 'n': return n_sprite;
    case 'o': return o_sprite;

    case 'p': return p_sprite;
    case 'q': return q_sprite;
    case 'r': return r_sprite;
    case 's': return s_sprite;

    case 't': return t_sprite;
    case 'u': return u_sprite;
    case 'v': return v_sprite;

    case 'w': return w_sprite;
    case 'x': return x_sprite;
    case 'y': return y_sprite;
    case 'z': return z_sprite;

    case ' ': return space_sprite;
    case '>': return arrow_sprite;
    
    default:  return NULL;
  }
}

char scancode_to_char(uint8_t scancode) {
  switch(scancode) {

    case 0x10: return 'q';
    case 0x11: return 'w';
    case 0x12: return 'e';
    case 0x13: return 'r';

    case 0x14: return 't';
    case 0x15: return 'y';
    case 0x16: return 'u';
    case 0x17: return 'i';

    case 0x18: return 'o';
    case 0x19: return 'p';
    case 0x1E: return 'a';
    case 0x1F: return 's';

    case 0x20: return 'd';
    case 0x21: return 'f';
    case 0x22: return 'g';
    case 0x23: return 'h';

    case 0x24: return 'j';
    case 0x25: return 'k';
    case 0x26: return 'l';
    case 0x2C: return 'z';

    case 0x2D: return 'x';
    case 0x2E: return 'c';
    case 0x2F: return 'v';
    case 0x30: return 'b';

    case 0x31: return 'n';
    case 0x32: return 'm';
    case 0x39: return ' ';
    
    default:  return 0;
  }
}

uint32_t get_node_color(Node* node) {
  if(node->state == NODE_HACKED) return GREEN;

  switch(node->type) {
    case NODE_FIREWALL: return RED;
    case NODE_ROUTER:   return CYAN;
    case NODE_DATABASE: return BLUE;
    case NODE_SERVER:   return PURPLE;
    default:            return GREY;
  }
}
