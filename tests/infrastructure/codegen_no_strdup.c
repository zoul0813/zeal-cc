/* Model a failed pool duplication at every codegen call site. */
#define cc_strdup unavailable_strdup
#include "../../src/codegen/codegen.c"

char* unavailable_strdup(const char* text) {
    (void)text;
    return NULL;
}
