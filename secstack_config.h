#pragma once

#include "include/bitree.h"
#include <stdint.h>

#define SECSTACK_DBG                      // undefine if you want to disable debug
#define SECSTACK_LOG_FILE ".secstack.log" // secstack log file

#define CNRY_ALIGNMENT_FILL 0x67          // byte used to fill alignment padding of canaries
#define CANARY_SIZE 8                     // size of canary in bytes
typedef BtNode* stk_elem_t;               // type of stack elements
#define STK_ELEM_PRINTF_FMT "%p"          // printf fmt used to print stack elements
#define STK_ELEM_SCANF_FMT  "%p"          // scanf fmt used to read stack elements
#define S_CNRY_PRINTF_LIT PRIx64          // printf fmt used to print struct canaries
typedef uint64_t struct_cnry_t;           // type of struct canaries
