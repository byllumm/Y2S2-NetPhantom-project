#ifndef _GAME_H_
#define _GAME_H_


#include <lcom/lcf.h>
#include <stdint.h>
#include "../io_devices/videocard/graphics.h"
#include "../io_devices/keyboard_mouse/mouse.h"
#include "../view/colors.h"
#include "../view/sprite.h"
#include "../view/view.h"
#include "game_utils.h"

typedef enum {
  NODE_FIREWALL,
  NODE_ROUTER,
  NODE_DATABASE,
  NODE_SERVER
} NodeType;

typedef enum {
  NODE_DEFAULT,
  NODE_SELECTED,
  NODE_HACKED
} NodeState;

typedef struct {
  uint16_t x, y;
  uint16_t radius;
  NodeType type;
  NodeState state;
} Node;

uint32_t get_node_color(Node *node);
void draw_node(Node *node);
void draw_network_map();
void draw_timer(int time);
bool is_mouse_over_node(Node *node);
void handle_node_click(Node *nodes, int num_nodes);
void handle_command(Node *node, const char *command);

#endif
