#include "common.h"
#include "cc_compat.h"

/* Global compiler context */
static compiler_ctx_t g_ctx = {0};

void cc_error(const char* msg) {
    g_ctx.error_count++;
    cc_print("ERROR: ");
    cc_print(msg);
    put_c('\n');
}

typedef struct cc_block_header {
    size_t size;
    bool free;
    struct cc_block_header* next;
} cc_block_header_t;

static char* g_memory_pool = NULL;
static size_t g_pool_size = 0;
static size_t g_pool_offset = 0;
static size_t g_pool_max = 0;
static cc_block_header_t* g_pool_head = NULL;

/* SDCC/Z80 uses byte alignment; host objects may require long-double alignment. */
#ifdef __SDCC
#define CC_ALIGNMENT ((size_t)1)
#else
typedef union { long double number; void* pointer; uint64_t integer; } cc_alignment_t;
typedef struct { char byte; cc_alignment_t aligned; } cc_alignment_probe_t;
#define CC_ALIGNMENT offsetof(cc_alignment_probe_t, aligned)
#endif
#define CC_HEADER_SIZE (((sizeof(cc_block_header_t) + CC_ALIGNMENT - 1) / CC_ALIGNMENT) * CC_ALIGNMENT)

static size_t cc_align_size(size_t size) {
#ifdef __SDCC
    return size; /* Byte alignment cannot overflow by rounding. */
#else
    if (size > (size_t)-1 - (CC_ALIGNMENT - 1)) {
        cc_error("Allocation size overflow");
        exit(1);
    }
    return ((size + CC_ALIGNMENT - 1) / CC_ALIGNMENT) * CC_ALIGNMENT;
#endif
}

void cc_reset_pool(void) {
    if (!g_memory_pool || g_pool_size <= CC_HEADER_SIZE) {
        cc_error("Memory pool not initialized");
        exit(1);
    }
    g_pool_offset = 0;
    g_pool_max = 0;
    g_pool_head = (cc_block_header_t*)g_memory_pool;
    g_pool_head->size = g_pool_size - CC_HEADER_SIZE;
    g_pool_head->free = true;
    g_pool_head->next = NULL;
}

static void cc_coalesce_free_blocks(void) {
    cc_block_header_t* cur = g_pool_head;
    while (cur && cur->next) {
        if (cur->free && cur->next->free) {
            cur->size += CC_HEADER_SIZE + cur->next->size;
            cur->next = cur->next->next;
            continue;
        }
        cur = cur->next;
    }
}

void* cc_malloc(size_t size) {
    if (size == 0) return NULL;

    size = cc_align_size(size);
    if (!g_pool_head) {
        cc_reset_pool();
    }
    cc_block_header_t* cur = g_pool_head;
    while (cur) {
        if (cur->free && cur->size >= size) {
            size_t remaining = cur->size - size;
            if (remaining >= CC_HEADER_SIZE + CC_ALIGNMENT) {
                cc_block_header_t* split = (cc_block_header_t*)((char*)cur + CC_HEADER_SIZE + size);
                split->size = remaining - CC_HEADER_SIZE;
                split->free = true;
                split->next = cur->next;
                cur->next = split;
                cur->size = size;
            }
            cur->free = false;
            g_pool_offset += CC_HEADER_SIZE + cur->size;
            if (g_pool_offset > g_pool_max) {
                g_pool_max = g_pool_offset;
            }
            return (char*)cur + CC_HEADER_SIZE;
        }
        cur = cur->next;
    }

    cc_error("Out of memory");
    exit(1);
}

#ifdef __SDCC
static uintptr_t heap_start = 0;
static uintptr_t heap_end = ((uintptr_t)0xC300);
uint16_t cc_init_pool_default(void) {
    __asm__(
        "  ld  hl, #s__HEAP     ; HL = start of heap\n"
        "  ld  (_heap_start), hl     ; store HL into `start`\n"
    );

    if(heap_end <= heap_start) {
        return cc_init_pool((void*)heap_start, 0);
    }
    return cc_init_pool((void*)heap_start, (size_t)(heap_end - heap_start));
}
#else
#ifndef CC_POOL_SIZE
#define CC_POOL_SIZE (32 * 1024)
#endif
char memory_pool[CC_POOL_SIZE];
uint16_t cc_init_pool_default(void) {
    return cc_init_pool(memory_pool, sizeof(memory_pool));
}
#endif

uint16_t cc_init_pool(void* pool, size_t size) {

    size_t adjustment = (size_t)((CC_ALIGNMENT - ((uintptr_t)pool % CC_ALIGNMENT)) % CC_ALIGNMENT);
    if (!pool || size <= adjustment || size - adjustment <= CC_HEADER_SIZE) {
        cc_error("Memory pool too small");
        exit(1);
    }
    g_memory_pool = (char*)pool + adjustment;
    g_pool_size = ((size - adjustment) / CC_ALIGNMENT) * CC_ALIGNMENT;
    g_pool_head = NULL;
    g_pool_offset = 0;
    g_pool_max = 0;
    cc_reset_pool();

    #if CC_DEBUG_POOL
    cc_print("pool size = ");
    put_hex(g_pool_size);
    cc_print("\n");
    #endif

    return (uint16_t)g_pool_size;
}

void cc_free(void* ptr) {
    if (!ptr) return;
    if (!g_pool_head) {
        return;
    }
    cc_block_header_t* header = (cc_block_header_t*)((char*)ptr - CC_HEADER_SIZE);
    if (header->free) return;
    header->free = true;
    if (g_pool_offset >= CC_HEADER_SIZE + header->size) {
        g_pool_offset -= CC_HEADER_SIZE + header->size;
    } else {
        g_pool_offset = 0;
    }
    cc_coalesce_free_blocks();
}

char* cc_strdup(const char* str) {
    if (!str) return NULL;

    size_t len = 0;
    const char* p = str;
    while (*p++) len++;

    char* copy = (char*)cc_malloc(len + 1);
    if (!copy) return NULL;

    for (size_t i = 0; i <= len; i++) {
        copy[i] = str[i];
    }

    return copy;
}
