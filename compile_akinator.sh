FLAGS="-g -O0 -Wall -Wextra -fsanitize=address"
SRC="src/bitree.c src/dot_api.c src/bitree_dump.c src/bitree_serialization.c akinator/main.c akinator/file_utils.c akinator/akinator_utils.c config/akinator_config.c secstack/src/secstack.c secstack/src/canary_utils.c secstack/src/dump_funcs.c"
BT_CFG_FLAG="-DBITREE_CUSTOM_CFG=\"../config/akinator_config.h\""
STACK_CFG_FLAG="-DSECSTACK_CUSTOM_CFG=\"../../secstack_config.h\""

gcc $FLAGS $BT_CFG_FLAG $STACK_CFG_FLAG $SRC -o aki

