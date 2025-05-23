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



xpm_map_t get_char_xpm(char c) {
  switch (c) {
    case 'A': return (xpm_map_t) a_xpm;
    case 'a': return (xpm_map_t) a_xpm;

    case 'B': return (xpm_map_t) b_xpm;
    case 'b': return (xpm_map_t) b_xpm;

    case 'C': return (xpm_map_t) c_xpm;
    case 'c': return (xpm_map_t) c_xpm;

    case 'D': return (xpm_map_t) d_xpm;
    case 'd': return (xpm_map_t) d_xpm;

    case 'E': return (xpm_map_t) e_xpm;
    case 'e': return (xpm_map_t) e_xpm;

    case 'F': return (xpm_map_t) f_xpm;
    case 'f': return (xpm_map_t) f_xpm;

    case 'G': return (xpm_map_t) g_xpm;
    case 'g': return (xpm_map_t) g_xpm;

    case 'H': return (xpm_map_t) h_xpm;
    case 'h': return (xpm_map_t) h_xpm;

    case 'I': return (xpm_map_t) i_xpm;
    case 'i': return (xpm_map_t) i_xpm;

    case 'J': return (xpm_map_t) j_xpm;
    case 'j': return (xpm_map_t) j_xpm;

    case 'K': return (xpm_map_t) k_xpm;
    case 'k': return (xpm_map_t) k_xpm;

    case 'L': return (xpm_map_t) l_xpm;
    case 'l': return (xpm_map_t) l_xpm;

    case 'M': return (xpm_map_t) m_xpm;
    case 'm': return (xpm_map_t) m_xpm;

    case 'N': return (xpm_map_t) n_xpm;
    case 'n': return (xpm_map_t) n_xpm;

    case 'O': return (xpm_map_t) o_xpm;
    case 'o': return (xpm_map_t) o_xpm;

    case 'P': return (xpm_map_t) p_xpm;
    case 'p': return (xpm_map_t) p_xpm;

    case 'Q': return (xpm_map_t) q_xpm;
    case 'q': return (xpm_map_t) q_xpm;

    case 'R': return (xpm_map_t) r_xpm;
    case 'r': return (xpm_map_t) r_xpm;

    case 'S': return (xpm_map_t) s_xpm;
    case 's': return (xpm_map_t) s_xpm;

    case 'T': return (xpm_map_t) t_xpm;
    case 't': return (xpm_map_t) t_xpm;

    case 'U': return (xpm_map_t) u_xpm;
    case 'u': return (xpm_map_t) u_xpm;

    case 'V': return (xpm_map_t) v_xpm;
    case 'v': return (xpm_map_t) v_xpm;

    case 'W': return (xpm_map_t) w_xpm;
    case 'w': return (xpm_map_t) w_xpm;

    case 'X': return (xpm_map_t) x_xpm;
    case 'x': return (xpm_map_t) x_xpm;

    case 'Y': return (xpm_map_t) y_xpm;
    case 'y': return (xpm_map_t) y_xpm;

    case 'Z': return (xpm_map_t) z_xpm;
    case 'z': return (xpm_map_t) z_xpm;

    case '0': return (xpm_map_t) zero_xpm;
  
    case '1': return (xpm_map_t) one_xpm;

    case '2': return (xpm_map_t) two_xpm;

    case '3': return (xpm_map_t) three_xpm;

    case '4': return (xpm_map_t) four_xpm;

    case '5': return (xpm_map_t) five_xpm;

    case '6': return (xpm_map_t) six_xpm;

    case '7': return (xpm_map_t) seven_xpm;

    case '8': return (xpm_map_t) eight_xpm;

    case '9': return (xpm_map_t) nine_xpm;

    case ' ': return (xpm_map_t) space_xpm;

    default: return NULL;
  }
}

void setup_number_sprites() {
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

void teardown_number_sprites() {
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
