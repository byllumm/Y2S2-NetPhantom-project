#ifndef _GAME_H_
#define _GAME_H_

#include <lcom/lcf.h>
#include <stdint.h>
#include "../io_devices/videocard/graphics.h"

typedef enum {
  NODE_FIREWALL,
  NODE_SERVER,
  NODE_DATABASE
} NodeType;

typedef enum {
  NODE_DEFAULT,
  NODE_SELECTED,
  NODE_HACKED
} NodeState;

typedef struct {
  int x, y;
  int radius;
  NodeType type;
  NodeState state;
} Node;

uint32_t get_node_color(Node *node);
void draw_node(Node *node);
bool is_mouse_over_node(Node *node);
void handle_node_click(Node *nodes, int num_nodes);
void apply_command_to_node(Node *node, const char *command);

#endif