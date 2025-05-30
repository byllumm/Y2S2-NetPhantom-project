#include "game.h"

FeedbackStatus feedback_status = FEEDBACK_NONE;

Node *current_node = NULL;
char command_buffer[46];
uint16_t command_len = 0;

Node network_nodes[NODE_COUNT] =
  {
    {100, 225, 30, NODE_FIREWALL, NODE_DEFAULT},
    {300, 125, 30, NODE_ROUTER, NODE_DEFAULT},
    {300, 225, 30, NODE_SERVER, NODE_DEFAULT},
    {200, 325, 30, NODE_ROUTER, NODE_DEFAULT},
    {450, 125, 30, NODE_FIREWALL, NODE_DEFAULT},
    {400, 325, 30, NODE_DATABASE, NODE_DEFAULT},
    {600, 200, 30, NODE_SERVER, NODE_DEFAULT}};

void draw_feedback_ball() {
  uint32_t color;
  switch (feedback_status) {
    case FEEDBACK_CORRECT: color = GREEN; break;
    case FEEDBACK_INCORRECT: color = RED; break;
    default: color = GREY; break;
  }
  draw_circle(750, 75, 15, color);
}

void draw_node(Node *node) {
  uint32_t color = get_node_color(node);

  if (node->state == NODE_DEFAULT) {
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

  for (int i = 0; i < NODE_COUNT; i++) {
    draw_node(&network_nodes[i]);
  }
}

void draw_timer(int time) {
  char time_str[3];

  snprintf(time_str, sizeof(time_str), "%02d", time);

  int start_x = 725;
  int start_y = 25;
  int spacing = 10;

  Sprite *first_digit_sprite = get_number_sprite(time_str[0]);
  Sprite *second_digit_sprite = get_number_sprite(time_str[1]);

  if (first_digit_sprite == NULL || second_digit_sprite == NULL)
    return;

  draw_sprite(first_digit_sprite, start_x, start_y);
  draw_sprite(second_digit_sprite, start_x + first_digit_sprite->width + spacing, start_y);
}

void draw_security_label() {
  const char *label = "SECURITY-TRACE:";
  int start_x = 25;
  int start_y = 25;

  for (int i = 0; label[i] != '\0'; i++) {
    Sprite *letter_sprite = get_uppercase_letter_sprite(label[i]);

    if (letter_sprite != NULL) {
      draw_sprite(letter_sprite, start_x, start_y);
      start_x += letter_sprite->width + 1;
    }
  }

  char *security_hint = "> reroute traffic to fool security";
  int hint_x = 25;
  int hint_y = 55;

  for(int i = 0; security_hint[i] != '\0'; i++) {
    Sprite *letter_sprite = get_letter_sprite(security_hint[i]);

    if(letter_sprite != NULL) {
      draw_sprite(letter_sprite, hint_x, hint_y);
      hint_x += letter_sprite->width + 1;
    }
  }
}

void draw_security_bar(int level) {
  draw_security_label();

  if (level < 0)
    level = 0;

  if (level > MAX_SECURITY_LEVEL)
    level = MAX_SECURITY_LEVEL;

  int start_x = 300;
  int start_y = 25;

  int total_width = MAX_SECURITY_LEVEL * SECURITY_SQUARES_SIZE + (MAX_SECURITY_LEVEL - 1) * SECURITY_SQUARES_SPACING;

  int total_height = SECURITY_SQUARES_SIZE;

  if (draw_rectangle_outline(start_x - 5, start_y - 5, total_width + 10, total_height + 10, WHITE) != 0)
    return;

  for (int i = 0; i < MAX_SECURITY_LEVEL; i++) {
    uint32_t color = (i < level) ? WHITE : DARK_GREY;

    if (draw_rectangle(start_x + i * (SECURITY_SQUARES_SIZE + SECURITY_SQUARES_SPACING), start_y, SECURITY_SQUARES_SIZE, SECURITY_SQUARES_SIZE, color) != 0)
      return;
  }
}

const char *get_expected_command(NodeType type) {
  switch (type) {
    case NODE_FIREWALL: return "> hack firewall";
    case NODE_ROUTER: return "> bypass router";
    case NODE_DATABASE: return "> decrypt database";
    case NODE_SERVER: return "> crash server";
    default: return "";
  }
}

void draw_terminal() {
  draw_rectangle(25, 425, 750, 150, BLACK);
  draw_rectangle_outline(25, 390, 750, 185, GREY);

  int hint_x = 37;
  int hint_y = 400;
  if (current_node != NULL && current_node->state == NODE_SELECTED) {
    const char *expected = get_expected_command(current_node->type);
    for (int i = 0; expected[i] != '\0'; i++) {
      Sprite *letter_sprite = get_letter_sprite(expected[i]);
      if (letter_sprite) {
        draw_sprite(letter_sprite, hint_x, hint_y);
        hint_x += letter_sprite->width;
      }
    }
  }

  int text_x = 37;
  int text_y = 445;

  for (int i = 0; i < command_len; i++) {
    Sprite *letter_sprite = get_letter_sprite(command_buffer[i]);
    if (letter_sprite) {
      draw_sprite(letter_sprite, text_x, text_y);
      text_x += letter_sprite->width;
    }
    else {
      continue;
    }
  }
}

bool is_mouse_over_node(Node *node) {
  int dx = mouse_info.x - node->x;
  int dy = mouse_info.y - node->y;
  return dx * dx + dy * dy <= node->radius * node->radius;
}

bool all_nodes_hacked() {
  for (int i = 0; i < NODE_COUNT; i++) {
    if (network_nodes[i].state != NODE_HACKED)
      return false;
  }
  return true;
}

void handle_node_click(Node *nodes, int num_nodes) {
  if (!mouse_info.left_button)
    return;

  for (int i = 0; i < num_nodes; i++) {
    if (is_mouse_over_node(&nodes[i])) {

      if (current_node != &nodes[i]) {

        if (current_node != NULL && current_node->state == NODE_SELECTED) {
          current_node->state = NODE_DEFAULT;
        }

        current_node = &nodes[i];
        if (current_node->state != NODE_HACKED) {
          current_node->state = NODE_SELECTED;
          feedback_status = FEEDBACK_NONE;
        }
      }

      return;
    }
  }
}

void handle_command(const char *command) {

  if (strcmp(command, "reroute traffic") == 0) {
    if (security_level > 4) {
      security_level = security_level - 4;
    }
    else {
      security_level = 0;
    }
    draw_security_bar(security_level);
    return;
  }

  if (current_node == NULL || current_node->state == NODE_HACKED)
    return;

  switch (current_node->type) {
    case NODE_FIREWALL:
      if (strcmp(command, "hack firewall") == 0) {
        current_node->state = NODE_HACKED;
        feedback_status = FEEDBACK_CORRECT;
      }
      else {
        feedback_status = FEEDBACK_INCORRECT;
      }
      break;

    case NODE_ROUTER:
      if (strcmp(command, "bypass router") == 0) {
        current_node->state = NODE_HACKED;
        feedback_status = FEEDBACK_CORRECT;
      }
      else {
        feedback_status = FEEDBACK_INCORRECT;
      }
      break;

    case NODE_DATABASE:
      if (strcmp(command, "decrypt database") == 0) {
        current_node->state = NODE_HACKED;
        feedback_status = FEEDBACK_CORRECT;
      }
      else {
        feedback_status = FEEDBACK_INCORRECT;
      }
      break;

    case NODE_SERVER:
      if (strcmp(command, "crash server") == 0) {
        current_node->state = NODE_HACKED;
        feedback_status = FEEDBACK_CORRECT;
      }
      else {
        feedback_status = FEEDBACK_INCORRECT;
      }
      break;
  }
  if (all_nodes_hacked()) {
    current_state = STATE_GAME_WIN;
    rtc_read(&end_time);
    end_time_set = true;
  }
}

void reset_game_state() {
  remaining_time = 99;
  security_level = 0;
  feedback_status = FEEDBACK_NONE;
  current_node = NULL;
  command_len = 0;
  command_buffer[0] = '\0';

  for (int i = 0; i < NODE_COUNT; i++) {
    network_nodes[i].state = NODE_DEFAULT;
  }
}
