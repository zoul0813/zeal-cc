#ifndef CC_COMPAT_H
#define CC_COMPAT_H

#ifdef __SDCC
#include <core.h>
#include "zos_text.h"
typedef void* unused;
#else
#include <string.h>
typedef void unused;
#define mem_set memset
#define mem_cpy memcpy
#define mem_cmp memcmp
#define str_cmp strcmp
#define str_len strlen
#define str_chr strchr
#define put_c(c) printf("%c", c);
#define cc_print(str) printf("%s", str)
#define put_hex(i) printf("%04x", i)
#endif

#endif /* CC_COMPAT_H */
