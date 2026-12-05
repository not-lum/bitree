#include "../include/bitree_dump.h"

#include <assert.h>
#include <ctype.h>


BtStatus bt_serialize(BtNode *root,
                      FILE *out_file) {
    assert(root != NULL);
    assert(out_file != NULL);

    bt_print(root, BT_PREORDER, out_file);
    
    return BT_OK;
}

static size_t count_whitespaces(char *str) {
    assert(str != NULL);

    size_t counter = 0;

    while (isspace(str[counter])) {
        counter++;
    }

    return counter;
}

static BtStatus bt_deserialize_body(char *buff, size_t *counter,
                                        BtNode **out_node) {
    assert(buff != NULL);
    assert(counter != NULL);
    assert(out_node != NULL);
    
    *counter += count_whitespaces(buff + *counter);

    BtStatus status = 0;

    if (buff[*counter] == '(') {
        if (*out_node == NULL) {
            status = bt_create((bitree_elem_t){}, out_node);
            if (status != BT_OK) return status;
        }

        (*counter)++;

        *counter += count_whitespaces(buff + *counter);

        char *end_ptr = BT_DESER_ELEM(buff + *counter, &(*out_node)->value);
        *counter += (size_t)end_ptr - (size_t)buff - *counter + 1;

        // fprintf(stderr, "LEFT recursion:\n");
        status = bt_deserialize_body(buff, counter, &(*out_node)->left);
        if (status != BT_OK) return status;

        // fprintf(stderr, "RIGHT recursion:\n");
        status = bt_deserialize_body(buff, counter, &(*out_node)->right);
        if (status != BT_OK) return status;

        #ifdef BT_USE_PARENT_FIELD
        if ((*out_node)->left != NULL)  (*out_node)->left->parent  = *out_node;
        if ((*out_node)->right != NULL) (*out_node)->right->parent = *out_node;
        #endif
    } else if (buff[*counter] == '#') {
        (*counter)++;
    } else if (buff[*counter] != '\0') {
        (*counter)++;
        status = bt_deserialize_body(buff, counter, out_node);
        if (status != BT_OK) return status;
    }

    return BT_OK;
}


BtStatus bt_deserialize(char *buff, BtNode **out_node) {
    assert(buff != NULL);
    assert(out_node != NULL);

    size_t counter = 0;
    return bt_deserialize_body(buff, &counter, out_node);
}
