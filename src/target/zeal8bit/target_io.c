/* Zeal 8-bit target implementation - I/O and logging */
#include <core.h>
#include <zos_vfs.h>

#include "common.h"
#include "target.h"


/* Global buffer for file reading - ZOS doesn't have malloc */
/* Place buffer higher to free space for DATA; stack still has headroom */
#define FILE_BUFFER_SIZE 512
static __at(0xC300) char file_buffer[FILE_BUFFER_SIZE];

struct reader {
    zos_dev_t dev;
    uint16_t buf_len;
    uint16_t pos;
    uint32_t buffer_start;
    uint32_t file_pos;
    bool failed;
    bool eof;
};

reader_t* reader_open(const char* filename) {
    zos_dev_t dev = open(filename, O_RDONLY);
    if (dev < 0) {
        return NULL;
    }
    reader_t* r = (reader_t*)cc_malloc(sizeof(reader_t));
    if (!r) {
        close(dev);
        return NULL;
    }
    r->dev = dev;
    r->buf_len = 0;
    r->pos = 0;
    r->buffer_start = 0;
    r->file_pos = 0;
    r->failed = false;
    r->eof = false;
    return r;
}

static int8_t reader_fill(reader_t* r) {
    if (r->failed || r->eof) return -1;
    r->buffer_start = r->file_pos;
    r->buf_len = FILE_BUFFER_SIZE;
    zos_err_t err = read(r->dev, file_buffer, &r->buf_len);
    r->pos = 0;
    if (err != ERR_SUCCESS || r->buf_len == 0) {
        r->failed = err != ERR_SUCCESS;
        r->eof = !r->failed;
        r->buf_len = 0;
        return -1;
    }
    r->file_pos += (uint32_t)r->buf_len;
    return 0;
}

int16_t reader_peek(reader_t* reader) {
    if (!reader || reader->failed) return -1;
    if (reader->pos >= reader->buf_len) {
        if (reader_fill(reader) < 0) {
            return -1;
        }
    }
    return (uint8_t)file_buffer[reader->pos];
}

int16_t reader_next(reader_t* reader) {
    int16_t ret = reader_peek(reader);
    if (ret != -1) reader->pos++;
    return ret;
}

int8_t reader_seek(reader_t* reader, uint32_t offset) {
    if (!reader || reader->failed) return -1;
    int32_t pos = (int32_t)offset;
    zos_err_t err = seek(reader->dev, &pos, SEEK_SET);
    if (err != ERR_SUCCESS) {
        reader->failed = true;
        reader->buf_len = reader->pos = 0;
        return -1;
    }
    reader->buf_len = 0;
    reader->pos = 0;
    reader->buffer_start = (uint32_t)pos;
    reader->file_pos = (uint32_t)pos;
    reader->eof = false;
    return 0;
}

uint32_t reader_tell(reader_t* reader) {
    if (!reader) return 0;
    return reader->buffer_start + (uint32_t)reader->pos;
}

bool reader_failed(reader_t* reader) {
    return !reader || reader->failed;
}

void reader_close(reader_t* reader) {
    if (!reader) return;
    if (reader->dev >= 0) {
        close(reader->dev);
    }
    cc_free(reader);
}

void log_msg(const char* message) {
    put_s(message);
}

void log_error(const char* message) {
    put_s(message);
}

output_t output_open(const char* filename) {
    rm(filename); // sometimes O_TRUNC doesn't work as expected?! :shrug:
    zos_dev_t dev = open(filename, O_RDWR | O_CREAT | O_TRUNC);
    if (dev < 0) {
        return (output_t)-1;
    }
    return (output_t)dev;
}

int8_t output_close(output_t handle) {
    if (!OUTPUT_VALID(handle)) return 0;
    zos_dev_t dev = (zos_dev_t)handle;
    return close(dev) == ERR_SUCCESS ? 0 : -1;
}

int8_t output_write(output_t handle, const char* data, uint16_t len) {
    if (!OUTPUT_VALID(handle) || !data) return -1;
    if (len == 0) return 0;
    zos_dev_t dev = (zos_dev_t)handle;
    /* ZOS requires each syscall buffer to lie within one 16 KiB virtual page. */
    const uint16_t page_size = 0x4000u;
    while (len) {
        uint16_t available = page_size - ((uintptr_t)data & (page_size - 1u));
        uint16_t chunk = len < available ? len : available;
        uint16_t written = chunk;
        if (write(dev, data, &written) != ERR_SUCCESS || written != chunk) return -1;
        data += chunk;
        len -= chunk;
    }
    return 0;
}

uint32_t output_tell(output_t handle) {
    if (handle < 0) return 0;
    zos_dev_t dev = (zos_dev_t)handle;
    int32_t pos = 0;
    zos_err_t err = seek(dev, &pos, SEEK_CUR);
    return (err == ERR_SUCCESS) ? (uint32_t)pos : 0;
}
