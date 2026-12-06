#include "../include/bitree.h"

#include <stdlib.h>
#include <assert.h>
#include <stdio.h>


const char *bt_error_str(BtStatus status) {
    switch (status) {
        case BT_OK:
            return "bitree ok";
        case BT_ALLOC_ERROR:
            return "bitree alloc failed";
        case BT_UNABLE_TO_FORM_CMD:
            return "unable to from cmd to compile dot";
        case BT_WALK_STOPPED:
            return "walk on tree stopped";
        case BT_STATUS_NONE:
            return "no status provided";
        default:
            return "unknown error";
    }
}

BtStatus bt_create(bitree_elem_t value, BtNode **out_root) {
    assert(out_root != NULL);

    BtNode *root = calloc(1, sizeof(BtNode));
    if (root == NULL)
        return BT_ALLOC_ERROR;

    root->value = value;

    #ifdef BT_USE_PARENT_FIELD
    root->parent = NULL;
    #endif

    *out_root = root;

    return BT_OK;
}

static void node_attach_to_new_parent_and_detach_from_old(BtNode *node, BtNode *new_parent) {
    assert(node != NULL);

    #ifdef BT_USE_PARENT_FIELD
        if (node->parent == NULL) {
            node->parent = new_parent;
            return; 
        }

        if (node->parent->left == node)
            node->parent->left = NULL;
        else if (node->parent->right == node)
            node->parent->right = NULL;

        node->parent = new_parent;
    #else
        (void)node;
        (void)new_parent;
    #endif
}

static void node_detach_from_parent(BtNode *node) {
    assert(node != NULL);

    node_attach_to_new_parent_and_detach_from_old(node, NULL);
}

static void node_destroy_no_parent_detach(BtNode *node) {
    assert(node != NULL);

    BT_DESTROY_ELEM(&node->value);
    free(node);
}

void node_destroy(BtNode *node) {
    if (node == NULL) return;

    node_detach_from_parent(node);

    #ifdef BT_USE_PARENT_FIELD
        if (node->left != NULL)  node->left->parent = NULL;
        if (node->right != NULL) node->right->parent = NULL;
    #endif

    node_destroy_no_parent_detach(node);
}

static void bt_destroy_recursive(BtNode *node) {
    if (node == NULL) return;

    bt_destroy_recursive(node->left);
    bt_destroy_recursive(node->right);

    node_destroy_no_parent_detach(node);
}

void bt_destroy(BtNode *node) {
    if (node == NULL) return;

    node_detach_from_parent(node);
    bt_destroy_recursive(node);
}

BtStatus bt_connect(BtNode *parent, BtChildKind ch_kind, BtNode *child) {
    assert(parent != NULL);
    // child can be NULL

    if (child != NULL)
        node_attach_to_new_parent_and_detach_from_old(child, parent);

    if (ch_kind == BT_LEFT_CHILD) {
        parent->left = child;
    } else {
        parent->right = child;
    }

    return BT_OK;
}

BtStatus bt_connect_left(BtNode *parent, BtNode *child) {
    return bt_connect(parent, BT_LEFT_CHILD, child);
}

BtStatus bt_connect_right(BtNode *parent, BtNode *child) {
    return bt_connect(parent, BT_RIGHT_CHILD, child);
}

BtStatus bt_add(BtNode *parent, BtChildKind kind, bitree_elem_t value, BtNode **out_child) {
    assert(parent != NULL);

    BtNode *new_node = calloc(1, sizeof(BtNode));
    if (new_node == NULL)
        return BT_ALLOC_ERROR;

    new_node->value = value;

    #ifdef BT_USE_PARENT_FIELD
    new_node->parent = parent;
    #endif

    if (kind == BT_LEFT_CHILD)
        parent->left = new_node;
    else
        parent->right = new_node;

    if (out_child != NULL)
        *out_child = new_node;

    return BT_OK;
}


BtNode *bt_get_child(BtNode *node, BtChildKind kind) {
    assert(node != NULL);

    if (kind == BT_LEFT_CHILD)
        return node->left;
    else 
        return node->right;
}

BtNode *bt_get_left(BtNode *node) {
    return bt_get_child(node, BT_LEFT_CHILD);
}

BtNode *bt_get_right(BtNode *node) {
    return bt_get_child(node, BT_RIGHT_CHILD);
}

BtStatus bt_add_right(BtNode *node, bitree_elem_t value, BtNode **out_child) {
    return bt_add(node, BT_RIGHT_CHILD, value, out_child);
}

BtStatus bt_add_left(BtNode *node, bitree_elem_t value, BtNode **out_child) {
    return bt_add(node, BT_LEFT_CHILD, value, out_child);
}

void bt_change(BtNode *node, bitree_elem_t value) {
    assert(node != NULL);

    node->value = value;
}

BtStatus bt_walk(BtNode *node, bt_walk_func_t func, void *ctx) {
    assert(func != NULL);

    if (node == NULL) {
        func(node, BT_EMPTY, ctx);
        return BT_OK;
    }

    if (func(node, BT_ENTER, ctx))
        return BT_WALK_STOPPED;

    if (bt_walk(node->left, func, ctx) != BT_OK)
        return BT_WALK_STOPPED;

    if (func(node, BT_IN, ctx))
        return BT_WALK_STOPPED;

    if (bt_walk(node->right, func, ctx) != BT_OK)
        return BT_WALK_STOPPED;

    if (func(node, BT_LEAVE, ctx))
        return BT_WALK_STOPPED;

    return BT_OK;
}

bool node_is_leaf(BtNode *node) {
    assert(node != NULL);

    if (node->left == NULL && node->right == NULL)
        return true;
    
    return false;
}
