#ifndef _GAME_UTILS_H_
#define _GAME_UTILS_H_

#include <lcom/lcf.h>
#include "../view/sprite.h"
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
#include "../xpm/symbols/space.xpm"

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

xpm_map_t get_char_xpm(char c);

void setup_number_sprites();
void teardown_number_sprites();
Sprite *get_number_sprite(char digit);

#endif
