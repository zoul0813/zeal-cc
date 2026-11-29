/* Host-compiled syscall fault injection for the real ZOS adapter logic. */
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#define __SDCC 1
#define __at(address)
#include "../../src/target/zeal8bit/target_io.c"
#include "../../src/target/zeal8bit/zos_text.c"

static int read_calls, close_calls, fail_read, fail_seek, fail_close, short_write;
static const char* expected_write;
static uint16_t total_written;
static int write_calls;
void* cc_malloc(size_t size) { return malloc(size); }
void cc_free(void* ptr) { free(ptr); }
static const char* expected_path;
static int open_calls, rm_calls;
zos_dev_t open(const char* path, uint8_t flags) {
    (void)flags;
    if (expected_path) assert(path != expected_path && strcmp(path, expected_path) == 0);
    open_calls++;
    return 0;
}
zos_err_t rm(const char* path) {
    if (expected_path) assert(path != expected_path && strcmp(path, expected_path) == 0);
    rm_calls++;
    return ERR_SUCCESS;
}
zos_err_t close(zos_dev_t dev) { assert(dev == 0); close_calls++; return fail_close; }
zos_err_t seek(zos_dev_t dev, int32_t* pos, uint8_t whence) {
    (void)dev; (void)pos; (void)whence; return fail_seek;
}
zos_err_t read(zos_dev_t dev, void* buf, uint16_t* len) {
    assert(dev == 0);
    read_calls++;
    if (fail_read) return ERR_FAILURE; /* Deliberately leave requested len untouched. */
    if (read_calls == 1) { ((char*)buf)[0] = 'x'; *len = 1; }
    else *len = 0;
    return ERR_SUCCESS;
}
zos_err_t write(zos_dev_t dev, const void* buf, uint16_t* len) {
    assert(dev == 0);
    assert(((uintptr_t)buf & 0x3fff) + *len <= 0x4000);
    if (expected_write) {
        assert(buf == expected_write + total_written);
        total_written += *len;
    }
    write_calls++;
    if (write_calls == short_write) (*len)--;
    return ERR_SUCCESS;
}
int main(void) {
    reader_t* r = reader_open("input");
    assert(reader_next(r) == 'x');
    fail_read = 1;
    assert(reader_peek(r) == -1 && reader_failed(r));
    assert(reader_next(r) == -1 && reader_peek(r) == -1);
    assert(read_calls == 2); /* No stale bytes or retry after failure. */
    assert(reader_seek(r, 0) < 0);
    reader_close(r);

    fail_read = 0; read_calls = 0;
    r = reader_open("input");
    assert(reader_next(r) == 'x');
    assert(reader_next(r) == -1 && !reader_failed(r));
    assert(reader_next(r) == -1 && read_calls == 2);
    assert(reader_seek(r, 0) == 0); /* Explicit seek resets normal EOF. */
    fail_seek = 1;
    assert(reader_seek(r, 0) < 0 && reader_failed(r));
    assert(reader_next(r) == -1);
    reader_close(r);

    output_t out = output_open("output");
    assert(out == 0 && OUTPUT_VALID(out));
    assert(output_write(out, "x", 1) == 0);
    static char pages[3 * 0x4000];
    char* boundary = pages + (0x4000 - ((uintptr_t)pages & 0x3fff));
    expected_path = boundary - 1;
    strcpy(boundary - 1, "x");
    out = output_open(expected_path);
    assert(out == 0);
    r = reader_open(expected_path);
    assert(r);
    reader_close(r);
    char too_long[PATH_MAX + 1];
    memset(too_long, 'a', PATH_MAX);
    too_long[PATH_MAX] = 0;
    int opens = open_calls, removals = rm_calls;
    assert(!reader_open(too_long) && !OUTPUT_VALID(output_open(too_long)));
    assert(open_calls == opens && rm_calls == removals);
    expected_write = boundary - 1;
    strcpy(boundary - 1, "diagnostic");
    write_calls = total_written = 0;
    log_error(expected_write);
    assert(write_calls == 2 && total_written == strlen(expected_write));
    total_written = 0;
    write_calls = 0;
    assert(output_write(out, expected_write, 0x4002) == 0);
    assert(write_calls == 3 && total_written == 0x4002);
    write_calls = total_written = 0;
    short_write = 2;
    assert(output_write(out, expected_write, 0x4002) < 0);
    assert(write_calls == 2);
    fail_close = 1;
    assert(output_close(out) < 0);
    assert(close_calls == 4);
    assert(output_close(OUTPUT_INVALID) == 0 && close_calls == 4);
    return 0;
}
