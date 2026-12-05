#pragma once

#define BITREE_DEBUG
typedef char *bitree_elem_t;
#define BT_DESTROY_ELEM destroy_str
#define BT_SER_ELEM     ser_str
#define BT_DOT_SER_ELEM dot_ser_str
#define BT_DESER_ELEM   deser_str

#include <stdio.h>
#include <assert.h>

static void destroy_str(bitree_elem_t *) {}

static void ser_str(bitree_elem_t value, FILE *file) {
    assert(file != NULL);
    fprintf(file, "\"%s\"", value);
}

static void dot_ser_str(bitree_elem_t value, FILE *file) {
    assert(file != NULL);
    fprintf(file, "\\\"%s\\\"", value);
}

static char *deser_str(char *buff, bitree_elem_t *value) {
    assert(buff != NULL);
    assert(value != NULL);

    int bytes_read = 0;
    sscanf(buff, "\"%[^\"]\"%n", *value, &bytes_read);
    
    return buff + bytes_read - 1;
}
