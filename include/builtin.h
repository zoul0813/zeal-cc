#ifndef CC_BUILTIN_H
#define CC_BUILTIN_H

#include <stdint.h>
#include "ast_format.h"
#include "cc_compat.h"

typedef struct {
    uint8_t base;
    uint8_t depth;
} builtin_param_t;

typedef struct {
    const char* name;
    uint8_t return_base;
    uint8_t param_count;
    builtin_param_t params[3];
} builtin_signature_t;

static const builtin_signature_t* builtin_lookup(const char* name) {
    static const builtin_signature_t signatures[] = {
        {"putchar", AST_BASE_INT, 1, {{AST_BASE_INT, 0}}},
        {"fflush_stdout", AST_BASE_INT, 0, {{0, 0}}},
        {"open", AST_BASE_CHAR, 2, {{AST_BASE_CHAR, 1}, {AST_BASE_CHAR | AST_BASE_FLAG_UNSIGNED, 0}}},
        {"read", AST_BASE_CHAR | AST_BASE_FLAG_UNSIGNED, 3,
            {{AST_BASE_CHAR, 0}, {AST_BASE_VOID, 1}, {AST_BASE_INT | AST_BASE_FLAG_UNSIGNED, 1}}},
        {"close", AST_BASE_CHAR | AST_BASE_FLAG_UNSIGNED, 1, {{AST_BASE_CHAR, 0}}},
        {"exit", AST_BASE_VOID, 1, {{AST_BASE_CHAR | AST_BASE_FLAG_UNSIGNED, 0}}}
    };
    for (uint8_t i = 0; i < sizeof(signatures) / sizeof(signatures[0]); i++) {
        if (str_cmp(name, signatures[i].name) == 0) return &signatures[i];
    }
    return NULL;
}

#endif
