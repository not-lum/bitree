#include <stdio.h>
#include "bitree.h"

#define MAX_DIRNAME_SIZE 128
#define MAX_IMG_DIRNAME_SIZE MAX_DIRNAME_SIZE + 3
#define MAX_IMG_LOGPATH_SIZE MAX_IMG_DIRNAME_SIZE + 10

typedef enum {
    LOG_OK = 0,
    LOG_CANNOT_STRFTIME,
    LOG_CANNOT_GET_TIME,
    LOG_CANNOT_WRITE_TO_BUFF,
    LOG_CANNOT_OPEN_DUMPFILE,
    LOG_CANNOT_MAKE_DIR,
    LOG_CANNOT_OPEN_LOG_FILE,
    LOG_PATH_IS_TOO_LONG
} LogStatus;

typedef struct {
    char dirname[MAX_DIRNAME_SIZE];
    char filename[MAX_IMG_LOGPATH_SIZE];
    FILE *log_file;
    size_t img_counter;
} BtLogger;

const char *log_error_str(LogStatus status);
#define BT_LOG(node, logger, status, msg) bt_log((node), (logger), (status), __func__, (msg))
LogStatus bt_log(Node *node, BtLogger *logger, BiTreeStatus bt_status,
                 const char *funcname, const char *msg);
LogStatus bt_init_logger(const char *dirname, BtLogger *logger);
void bt_destroy_logger(BtLogger *logger);