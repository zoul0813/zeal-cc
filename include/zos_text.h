#ifndef CC_ZOS_TEXT_H
#define CC_ZOS_TEXT_H

#include <zos_vfs.h>

/* Copy the whole path, including its NUL, into a caller's ZOS stack buffer. */
zos_err_t cc_copy_path(char dst[PATH_MAX], const char* src);
zos_err_t cc_write_all(zos_dev_t dev, const char* data, uint16_t len);
void cc_print(const char* text);

#endif
