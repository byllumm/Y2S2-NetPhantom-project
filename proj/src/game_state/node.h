#ifndef _NODE_H_
#define _NODE_H_

#include <stdint.h>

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
  uint16_t x, y, radius;
  NodeType type;
  NodeState state;
} Node;

#define NODE_COUNT 7

#endif
