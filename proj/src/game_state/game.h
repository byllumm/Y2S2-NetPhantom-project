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
#include "node.h"
#include "security.h"

uint32_t get_node_color(Node *node);

void draw_node(Node *node);
void draw_network_map();

void draw_timer(int time);

void draw_security_label();
void draw_security_bar(int level);

bool is_mouse_over_node(Node *node);
void handle_node_click(Node *nodes, int num_nodes);
void handle_command(Node *node, const char *command);

#endif
