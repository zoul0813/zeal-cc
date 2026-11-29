/* The native ZOS driver runs each stage in its own address space. */
#ifdef __SDCC
#include <core.h>
#include <zos_sys.h>
#include <zos_vfs.h>

#include "publish.h"
#include "zos_text.h"
#define AST WORK "/input.ast"
#define ASM WORK "/output.asm"
#define BIN WORK "/output.bin"

/* The native driver stack is in the private upper ZOS page. Keep syscall
   paths and the exec argument block there, including their terminators. */
static int stage(const char *program, const char *first, const char *second) {
    char args[PATH_MAX], executable[PATH_MAX];
    const char *argv[] = {args};
    unsigned int len = str_len(first);
    uint8_t status = 0;
    if (len + (second ? 1 + str_len(second) : 0) >= sizeof(args)) {
        cc_print("cc: argument path too long for "); cc_print(program); cc_print("\n");
        return ERR_PATH_TOO_LONG;
    }
    str_cpy(args, first);
    if (second) {
        args[len++] = ' ';
        str_cpy(args + len, second);
    }
    zos_err_t err = cc_copy_path(executable, program);
    if (err) return err;
    err = exec(EXEC_PRESERVE_PROGRAM, executable, argv, &status);
    if (err || status) {
        cc_print("cc: failed "); cc_print(program); cc_print(" status ");
        put_u8(err ? err : status); cc_print("\n");
    }
    return err ? err : status;
}

/* Resolve the destination directory before cc-work exists. This prevents a
   user-supplied output path from referring to a private intermediate. */
static int check_output_parent(const char *path) {
    char args[PATH_MAX];
    const char *slash = str_chrr(path, '/');
    if (!slash) return 0;
    unsigned int len = slash - path + 1;
    if (len >= sizeof(args)) return ERR_PATH_TOO_LONG;
    str_cpyn(args, path, len);
    args[len] = 0;
    zos_dev_t parent = opendir(args);
    if (parent < 0) return -parent;
    return close(parent);
}

int main(int argc, char **argv) {
    char output[PATH_MAX];
    char work[] = WORK, ast[] = AST, listing[] = ASM, binary[] = BIN, backup[] = SAVE;
    if (!argc) goto usage;
    char *src = argv[0];
    int asm_only = 0, keep_backup = 0;
    if (src[0] == '-' && src[1] == 'S' && src[2] == ' ') {
        asm_only = 1;
        src += 3;
    }
    char *dst = str_chr(src, ' ');
    if (dst) {
        *dst++ = 0;
        if (str_chr(dst, ' ') || !str_ends_with(dst, ".asm")) goto usage;
        asm_only = 1;
    }
    if (!str_ends_with(src, ".c") || str_len(src) + 2 >= sizeof(output)) goto usage;
    if (!dst) {
        str_cpy(output, src);
        str_cpy(output + str_len(src) - 2, asm_only ? ".asm" : ".bin");
    } else if (cc_copy_path(output, dst)) {
        cc_print("cc: output path too long\n");
        return ERR_PATH_TOO_LONG;
    }
    dst = output;
    int err = check_output_parent(dst);
    if (err) { cc_print("cc: cannot open output directory\n"); return err; }
    /* A private directory owns every intermediate. Never reuse stale files. */
    err = mkdir(work);
    if (err) { cc_print("cc: cannot create cc-work\n"); return err; }
    err = stage("T:/bin/cc_parse", src, ast);
    if (!err) err = stage("T:/bin/cc_semantic", ast, 0);
    if (!err) err = stage("T:/bin/cc_codegen", ast, listing);
    if (!err && !asm_only) err = stage("T:/bin/zealasm", listing, binary);
    if (!err && !asm_only) {
        /* Zealasm can return success with an empty file after a label error. */
        zos_stat_t info;
        err = stat(binary, &info);
        if (err || !info.s_size) {
            cc_print("cc: missing or empty assembler output\n");
            if (!err) err = ERR_FAILURE;
        }
    }
    if (!err) {
        err = publish(asm_only ? listing : binary, dst, &keep_backup);
        if (err) { cc_print("cc: could not publish output, status "); put_u8(err); cc_print("\n"); }
    }
    rm(ast); rm(listing); rm(binary);
    if (!keep_backup) { rm(backup); rm(work); }
    return err;
usage:
    cc_print("usage: cc [-S] source.c [output.asm]\n");
    return ERR_INVALID_PARAMETER;
}
#else
#include <stdio.h>
int main(void) {
    fputs("cc is the ZOS driver. Use the native cc_parse, cc_semantic and cc_codegen stages on the host.\n", stderr);
    return 2;
}
#endif
