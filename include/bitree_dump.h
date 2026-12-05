#pragma once

#include "../include/bitree.h"

#include <stdio.h>
#include <stdbool.h>

#define MAX_CMD_LEN 100

typedef enum {
    BT_PREORDER = 0,
    BT_INORDER,
    BT_POSTORDER
} BtWalkKind;

BtStatus compile_dot(const char* inp_filename, const char *out_filename);
void bt_print(BtNode *root, BtWalkKind kind, FILE *ctx);
bool form_cmd(char cmd[MAX_CMD_LEN],
              const char *inp_filename,
              const char *out_filename);
void bt_dump_to_dot(BtNode *root, FILE *ctx);
void bt_dump_to_img(BtNode *, const char *);