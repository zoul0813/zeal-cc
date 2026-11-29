#include "zos_text.h"
#include <core.h>
#include <zos_sys.h>

zos_err_t cc_copy_path(char dst[PATH_MAX], const char* src) {
    if (!src) return ERR_INVALID_PARAMETER;
    for (uint16_t i = 0; i < PATH_MAX; i++) {
        dst[i] = src[i];
        if (!dst[i]) return ERR_SUCCESS;
    }
    return ERR_PATH_TOO_LONG;
}

zos_err_t cc_write_all(zos_dev_t dev, const char* data, uint16_t len) {
    /* ZOS remaps only the page containing the first byte of each syscall. */
    while (len) {
        uint16_t available = 0x4000u - ((uintptr_t)data & 0x3fffu);
        uint16_t chunk = len < available ? len : available;
        uint16_t written = chunk;
        zos_err_t err = write(dev, data, &written);
        if (err) return err;
        if (written != chunk) return ERR_FAILURE;
        data += chunk;
        len -= chunk;
    }
    return 0;
}

void cc_print(const char* text) {
    zos_err_t err = cc_write_all(DEV_STDOUT, text, str_len(text));
    if (err) exit(err);
}
