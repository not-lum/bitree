#include "../include/bitree_log.h"
#include "../include/bitree_dump.h"
#include "../include/bitree.h"
#include <assert.h>
#include <endian.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>

#define LOGDIR_MODE 0755

const char *log_error_str(LogStatus status) {
    switch (status) {
        case LOG_OK:
            return "log ok";
        case LOG_CANNOT_STRFTIME:
            return "unable to format time";
        case LOG_CANNOT_GET_TIME:
            return "unable to get time";
        case LOG_CANNOT_WRITE_TO_BUFF:
            return "unable to write to buffer in memory";
        case LOG_CANNOT_OPEN_DUMPFILE:
            return "unable to open dumpfile";
        case LOG_CANNOT_MAKE_DIR:
            return "unable to make dir";
        case LOG_CANNOT_OPEN_LOG_FILE:
            return "unable to open log file";
        case LOG_PATH_IS_TOO_LONG:
            return "path to file is too long";
        default:
            return "unknown error";
    }
}

static LogStatus unite_paths(char *buff,
                      const char *path1, const char *path2,
                      size_t max_size) {
    assert(buff != NULL);
    assert(path1 != NULL);
    assert(path2 != NULL);
    
    int len = snprintf(buff, max_size, "%s/%s",
                       path1, path2);
    if (len >= (int)max_size || len < 0)
        return LOG_PATH_IS_TOO_LONG;

    return LOG_OK;
}


static LogStatus gen_time_str(char *buff, const char *fmt, size_t max_size) {
    assert(buff != NULL);
    assert(fmt != NULL);
    assert(max_size > 0);

    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    if (tm == NULL)
        return LOG_CANNOT_GET_TIME;

    if (strftime(buff, max_size, fmt, tm) == 0)
        return LOG_CANNOT_STRFTIME;

    return LOG_OK;
}

static LogStatus gen_img_filename(BtLogger *logger, char *buff, int max_size) {
    ON_BT_DEBUG(
    
    assert(logger != NULL);
    assert(buff != NULL);
    assert(max_size > 0);

    int len = snprintf(buff, max_size, "%s/img/img_%zu.png",
                       logger->dirname, logger->img_counter);
    if (len >= max_size || len < 0)
        return LOG_PATH_IS_TOO_LONG;

    logger->img_counter++;

    return LOG_OK;

    )
} 

static LogStatus gen_dbg_dirname(const char *dirname, char *out_buff, size_t max_size) {
    ON_BT_DEBUG(
    assert(dirname != NULL);
    assert(out_buff != NULL);
    assert(max_size != 0);

    char time_str[64] = {};
    LogStatus status = gen_time_str(time_str, "%Y_%m_%d_%H_%M_%S", 64);
    if (status != LOG_OK)
        return status;

    return unite_paths(out_buff, dirname, time_str, max_size);

    )
}

static LogStatus make_logdir(const char *dirname) {
    assert(dirname != NULL);

    int status = mkdir(dirname, LOGDIR_MODE);
    if (status < 0)
        return LOG_CANNOT_MAKE_DIR;

    return LOG_OK;
}


LogStatus bt_init_logger(const char *dirname, BtLogger *logger) {
    ON_BT_DEBUG(
    assert(dirname != NULL);

    LogStatus status = gen_dbg_dirname(dirname, logger->dirname, MAX_DIRNAME_SIZE);
    if (status != LOG_OK) return status;

    status = make_logdir(logger->dirname);
    if (status != LOG_OK) return status;
    
    char img_logdir[MAX_IMG_DIRNAME_SIZE] = {};
    status = unite_paths(img_logdir, logger->dirname, "img", MAX_IMG_DIRNAME_SIZE);
    if (status != LOG_OK) return status;

    status = make_logdir(img_logdir);
    if (status != LOG_OK) return status;

    status = unite_paths(logger->filename, logger->dirname, "log.html", MAX_IMG_LOGPATH_SIZE);
    if (status != LOG_OK) return status;

    FILE *log_file = fopen(logger->filename, "w");
    if (log_file == NULL) return LOG_CANNOT_OPEN_LOG_FILE;

    setvbuf(log_file, NULL, _IONBF, 0);
    
    fputs("<pre>\n", log_file);

    logger->log_file = log_file;

    )

    return LOG_OK;
}

void bt_destroy_logger(BtLogger *logger) { // TODO: maybe rename to bt_close_logger
    ON_BT_DEBUG(
    if (logger == NULL) return;

    fclose(logger->log_file);
    *logger = (BtLogger){};
    )
}

static void bt_log_status(FILE *log_file, BtStatus status) {
    ON_BT_DEBUG(

    fputs("<h2>BiTree status: ", log_file);

    const char *color = NULL;
    switch (status) {
        case BT_OK:          color = "green"; break;
        case BT_STATUS_NONE: color = "grey";  break;
        default:             color = "red";   break;
    }

    fprintf(log_file,
            "<span style=\"color: %s;\">\"%s\"</span></h2>\n",
            color, bt_error_str(status));

    )
}

#define MAX_PATH_TO_IMG_SIZE MAX_IMG_LOGPATH_SIZE + 30
LogStatus bt_log(BtNode *node, BtLogger *logger, BtStatus bt_status,
                  const char *funcname, const char *msg) {
    ON_BT_DEBUG(
    assert(node != NULL);
    assert(logger != NULL);
    assert(funcname != NULL);
    assert(msg != NULL);

    char time_str[64] = {};
    LogStatus status = gen_time_str(time_str, "%Y.%m.%d %H:%M:%S", 64);
    if (status != LOG_OK) return status;

    fprintf(logger->log_file,
            "<h1>%s | Called from <span style=\"color: blue;\">'%s'</span></h1>\n"
            "<hr>\n"
            "<h2>Message: <i>\"%s\"</i></h2>\n", time_str, funcname, msg);
    
    bt_log_status(logger->log_file, bt_status);
    
    char img_filename[MAX_PATH_TO_IMG_SIZE] = {};
    status = gen_img_filename(logger, img_filename, MAX_PATH_TO_IMG_SIZE);
    if (status != LOG_OK) return status;

    bt_dump_to_img(node, img_filename);
    fprintf(logger->log_file,
            "<img src=\"../../%s\">\n"
            "<br>\n"
            "<hr>\n\n", img_filename);
    )

    return LOG_OK;
}