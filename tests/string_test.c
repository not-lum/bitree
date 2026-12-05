// compile with -DBT_CUSTOM_CFG="../config/string_config.h"
// or via compile.sh: ./compile.sh test/string_test.c "../config/string_config.h"

#include "../include/bitree.h"
#include "../include/bitree_dump.h"
#include "../include/bitree_log.h"
#include <stdio.h>

#define DOT_FILENAME "/tmp/tree_dump.dot"
#define IMG_FILENAME "./a.png"

int main() {
    BtLogger logger = {};
    LogStatus l_status = bt_init_logger("logs", &logger);
    if (l_status != LOG_OK) fprintf(stderr, "Logging error: %s\n", log_error_str(l_status));

    BtNode *root = NULL;
    BtStatus status = bt_create("root", &root);
    BT_LOG(root, &logger, status, "created root");
    
    BtNode *left_child = NULL;
    status = bt_add_left(root, "left", &left_child);
    BT_LOG(root, &logger, status, "added left");

    status = bt_add_left(left_child, "left of left", &left_child);
    BT_LOG(root, &logger, status, "added left of left");

    status = bt_add_right(left_child, "right of left of left", NULL);
    BT_LOG(root, &logger, status, "right of left of left");

    BtNode *right_child = NULL;
    status = bt_add_right(root, "abracadabra", &right_child);
    BT_LOG(root, &logger, status, "right of left of left");

    status = bt_add_right(right_child, "bibobabobus", &right_child);
    BT_LOG(root, &logger, status, "right of left of left");

    status = bt_add_right(right_child, "fffff", &right_child);
    BT_LOG(root, &logger, status, "right of left of left");

    status = bt_add_right(right_child, "aaaaa aa", &right_child);
    BT_LOG(root, &logger, status, "right of left of left");

    fputc('\n', stdout);
    bt_print(root, BT_PREORDER,stdout);
    fputc('\n', stdout);

    bt_destroy(root);
    bt_destroy_logger(&logger);
}