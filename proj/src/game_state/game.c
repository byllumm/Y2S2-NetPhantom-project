#include "game.h"

#define NODE_COUNT 7

Node network_nodes[NODE_COUNT] = {
  {100, 200, 30, NODE_FIREWALL, NODE_DEFAULT},
  {300, 100, 30, NODE_ROUTER, NODE_DEFAULT},
  {300, 200, 30, NODE_SERVER, NODE_DEFAULT},
  {200, 300, 30, NODE_ROUTER, NODE_DEFAULT},
  {450, 100, 30, NODE_FIREWALL, NODE_DEFAULT},
  {400, 300, 30, NODE_DATABASE, NODE_DEFAULT},
  {600, 175, 30, NODE_SERVER, NODE_DEFAULT}
};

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

void draw_node(Node *node) {
  uint32_t color = get_node_color(node);

  if(node->state == NODE_DEFAULT) {
    draw_circunference(node->x, node->y, node->radius, color);
  }
  else {
    draw_circle(node->x, node->y, node->radius, color);
  }
}

void draw_network_map() {

  draw_line(network_nodes[0].x, network_nodes[0].y, network_nodes[1].x, network_nodes[1].y, GREY);
  draw_line(network_nodes[0].x, network_nodes[0].y, network_nodes[2].x, network_nodes[2].y, GREY);
  draw_line(network_nodes[0].x, network_nodes[0].y, network_nodes[3].x, network_nodes[3].y, GREY);
  draw_line(network_nodes[1].x, network_nodes[1].y, network_nodes[2].x, network_nodes[2].y, GREY);
  draw_line(network_nodes[1].x, network_nodes[1].y, network_nodes[4].x, network_nodes[4].y, GREY);
  draw_line(network_nodes[2].x, network_nodes[2].y, network_nodes[3].x, network_nodes[3].y, GREY);
  draw_line(network_nodes[2].x, network_nodes[2].y, network_nodes[5].x, network_nodes[5].y, GREY);
  draw_line(network_nodes[3].x, network_nodes[3].y, network_nodes[5].x, network_nodes[5].y, GREY);
  draw_line(network_nodes[4].x, network_nodes[4].y, network_nodes[5].x, network_nodes[5].y, GREY);
  draw_line(network_nodes[4].x, network_nodes[4].y, network_nodes[6].x, network_nodes[6].y, GREY);
  draw_line(network_nodes[5].x, network_nodes[5].y, network_nodes[6].x, network_nodes[6].y, GREY);

  for(int i = 0; i < NODE_COUNT; i++) {
    draw_node(&network_nodes[i]);
  }
}

void draw_timer(int time) {
  char time_str[3];

  snprintf(time_str, sizeof(time_str), "%02d", time);

  int x = 725;
  int y = 25;
  int spacing = 10;

  Sprite *first_digit_sprite = get_number_sprite(time_str[0]);
  Sprite *second_digit_sprite = get_number_sprite(time_str[1]);

  if(first_digit_sprite == NULL || second_digit_sprite == NULL) return;

  draw_sprite(first_digit_sprite, x, y);
  draw_sprite(second_digit_sprite, x + first_digit_sprite->width + spacing, y);
}

bool is_mouse_over_node(Node *node) {
  int dx = mouse_info.x - node->x;
  int dy = mouse_info.y - node->y;
  return dx * dx + dy * dy <= node->radius * node->radius;
}

void handle_node_click(Node* nodes, int num_nodes) {
  for(int i = 0; i < num_nodes; i++) {
    if(is_mouse_over_node(&nodes[i])) {
      nodes[i].state = NODE_SELECTED;
    }
    else {
      nodes[i].state = NODE_DEFAULT;
    }
  }
}

void handle_command(Node *node, const char *command) {

  if(strcmp(command, "reroute traffic") == 0) {
    // reduce_trace_bar();
    return;
  }

  if(node == NULL || node->state == NODE_HACKED) return;

  switch(node->type) {
    case NODE_FIREWALL:
      if(strcmp(command, "hack firewall") == 0) {
        node->state = NODE_HACKED;
      }
      break;

    case NODE_ROUTER:
      if(strcmp(command, "bypass router") == 0) {
        node->state = NODE_HACKED;
      }
      break;

    case NODE_DATABASE:
      if(strcmp(command, "decrypt database") == 0) {
        node->state = NODE_HACKED;
      }
      break;

    case NODE_SERVER:
      if(strcmp(command, "crash server") == 0) {
        node->state = NODE_HACKED;
      }
      break;
  }
}
