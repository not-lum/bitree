#pragma once

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

// BiTree configuration:
#ifndef BT_CUSTOM_CFG
#   include "../config/default_config.h"
#else
#   include BT_CUSTOM_CFG
#endif

#ifdef BT_DEBUG
#   define ON_BT_DEBUG(...) __VA_ARGS__
#else
#   define ON_BT_DEBUG(...)
#endif

typedef struct Node {
    bitree_elem_t value;

    #ifdef BT_USE_PARENT_FIELD
    struct Node *parent;
    #endif

    struct Node *left;
    struct Node *right;
} Node;

typedef enum {
    BT_LEFT_CHILD = 0, 
    BT_RIGHT_CHILD
} BtChildKind;

typedef enum {
    BT_OK = 0,
    BT_ALLOC_ERROR,
    BT_UNABLE_TO_FORM_CMD,
    BT_WALK_STOPPED,
    BT_ERROR
} BtStatus;

typedef enum {
    BT_ENTER = 0,
    BT_IN,
    BT_LEAVE,
    BT_EMPTY
} BtWalkState;

typedef bool (*bt_walk_func_t)(Node* node, BtWalkState state, void *ctx);
// typedef void (*bt_destroy_elem_func_t)(bitree_elem_t *);
// typedef void (*bt_deser_elem_func_t)(char *, bitree_elem_t *);
// typedef void (*bt_ser_elem_func_t)(bitree_elem_t *, char *);

const char *bt_error_str(BtStatus status);
BtStatus bt_create(bitree_elem_t value, Node **out_root);
void bt_change(Node *node, bitree_elem_t value);
void node_destroy(Node *node);
void bt_destroy(Node *node);
BtStatus bt_add(Node *node, BtChildKind kind, bitree_elem_t value, Node **out_child);
BtStatus bt_add_left(Node *node, bitree_elem_t value, Node **);
BtStatus bt_add_right(Node *node, bitree_elem_t value, Node **);
BtStatus bt_connect(Node *parent, BtChildKind ch_kind, Node *child);
BtStatus bt_connect_left(Node *parent, Node *child);
BtStatus bt_connect_right(Node *parent, Node *child);
Node *bt_get_child(Node *node, BtChildKind kind);
Node *bt_get_left(Node *node);
Node *bt_get_right(Node *node);
BtStatus bt_walk(Node *node, bt_walk_func_t func, void *ctx);
bool node_is_leaf(Node *node);

BtStatus bt_serialize(Node *root, FILE *out_file);
BtStatus bt_deserialize(char *buff, Node **out_node);