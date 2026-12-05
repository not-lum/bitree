#pragma once

#include "../include/bitree.h"
#include <stdio.h>

// DOT theme
#ifndef BT_CUSTOM_DOT_THEME
#   include "../dot_themes/default_theme.h"
#else
#   include BT_CUSTOM_DOT_THEME
#endif

typedef struct {
    const char *fillcolor;
    const char *label;
} NodeStyle;

void start_digraph(FILE *dot_file);
void set_default_style(FILE *dot_file);
void init_normal_node(FILE *dot_file, BtNode *node, bitree_elem_t label);
void init_empty_node(FILE *dot_file, const void *ind);
void connect_nodes(FILE *dot_file, const BtNode *first, const BtNode *second, const char *);
void connect_placeholder(FILE *dot_file, const void *first, const char *tag);
void end_digraph(FILE *dot_file);