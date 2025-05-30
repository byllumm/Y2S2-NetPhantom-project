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

typedef enum {
  FEEDBACK_NONE,
  FEEDBACK_CORRECT,
  FEEDBACK_INCORRECT
} FeedbackStatus;

extern Node *current_node;
extern Node network_nodes[NODE_COUNT];
extern char command_buffer[46];
extern uint16_t command_len;

uint32_t get_node_color(Node *node);

void draw_feedback_ball();
void draw_node(Node *node);
void draw_network_map();

void draw_timer(int time);

void draw_security_label();
void draw_security_bar(int level);

void draw_terminal();

const char* get_expected_command(NodeType type) ;

bool all_nodes_hacked();
bool is_mouse_over_node(Node *node);
void handle_node_click(Node *nodes, int num_nodes);
void handle_command(const char *command);

void reset_game_state();

#endif
