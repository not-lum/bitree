#pragma once

#include "../include/bitree.h"
#include <stdio.h>

// DOT theme
#ifndef BITREE_CUSTOM_DOT_THEME
#   include "../dot_themes/default_theme.h"
#else
#   include BITREE_CUSTOM_DOT_THEME
#endif

typedef struct {
    const char *fillcolor;
    const char *label;
} NodeStyle;

void start_digraph(FILE *dot_file);
void set_default_style(FILE *dot_file);
void init_normal_node(FILE *dot_file, Node *node, bitree_elem_t label);
void init_empty_node(FILE *dot_file, const void *ind);
void connect_nodes(FILE *dot_file, const Node *first, const Node *second, const char *);
void connect_placeholder(FILE *dot_file, const void *first, const char *tag);
void end_digraph(FILE *dot_file);