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

typedef struct BtNode {
    bitree_elem_t value;

    #ifdef BT_USE_PARENT_FIELD
    struct BtNode *parent;
    #endif

    struct BtNode *left;
    struct BtNode *right;
} BtNode;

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

typedef bool (*bt_walk_func_t)(BtNode* node, BtWalkState state, void *ctx);
// typedef void (*bt_destroy_elem_func_t)(bitree_elem_t *);
// typedef void (*bt_deser_elem_func_t)(char *, bitree_elem_t *);
// typedef void (*bt_ser_elem_func_t)(bitree_elem_t *, char *);

const char *bt_error_str(BtStatus status);
BtStatus bt_create(bitree_elem_t value, BtNode **out_root);
void bt_change(BtNode *node, bitree_elem_t value);
void node_destroy(BtNode *node);
void bt_destroy(BtNode *node);
BtStatus bt_add(BtNode *node, BtChildKind kind, bitree_elem_t value, BtNode **out_child);
BtStatus bt_add_left(BtNode *node, bitree_elem_t value, BtNode **);
BtStatus bt_add_right(BtNode *node, bitree_elem_t value, BtNode **);
BtStatus bt_connect(BtNode *parent, BtChildKind ch_kind, BtNode *child);
BtStatus bt_connect_left(BtNode *parent, BtNode *child);
BtStatus bt_connect_right(BtNode *parent, BtNode *child);
BtNode *bt_get_child(BtNode *node, BtChildKind kind);
BtNode *bt_get_left(BtNode *node);
BtNode *bt_get_right(BtNode *node);
BtStatus bt_walk(BtNode *node, bt_walk_func_t func, void *ctx);
bool node_is_leaf(BtNode *node);

BtStatus bt_serialize(BtNode *root, FILE *out_file);
BtStatus bt_deserialize(char *buff, BtNode **out_node);