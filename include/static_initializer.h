#ifndef STATIC_INITIALIZER_H
#define STATIC_INITIALIZER_H

#include "common.h"

enum {
    INIT_INTEGER, INIT_STRING, INIT_ADDRESS, INIT_ARRAY_NAME
};

typedef struct {
    uint8_t kind;
    uint16_t value; /* Integer bits or an AST string index. */
} static_initializer_t;

/* Consume one initializer from the validated AST. */
int8_t read_static_initializer(static_initializer_t* init);

#endif
