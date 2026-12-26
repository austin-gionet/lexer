#ifndef _FILE_H
#define _FILE_H

typedef enum {
    FILE_ACCESS_READ,
    FILE_ACCESS_WRITE,
    FILE_ACCESS_APPEND,
} File_Access;

typedef struct {
    int fd;
    File_Access access;
} File;

static const File FILE_INVALID = {.fd = -1};

static const File FILE_STDIN = {.fd = 0, .access = FILE_ACCESS_READ};
static const File FILE_STDOUT = {.fd = 1, .access = FILE_ACCESS_WRITE};
static const File FILE_STDERR = {.fd = 2, .access = FILE_ACCESS_WRITE};

static inline int file_valid(File file) {
    return file.fd >= 0;
}

static inline File file_open(const char *path, File_Access access, int create) {
    int flags;
    switch (access) {
    case FILE_ACCESS_READ:
        if (create) return FILE_INVALID;
        flags = 0;
        break;
    case FILE_ACCESS_WRITE:
        flags = 0x201;
        break;
    case FILE_ACCESS_APPEND:
        flags = 0x401;
        break;
    default: return FILE_INVALID;
    }
    if (create) flags |= 0x40;

    register int _rax __asm__("rax");
    register const char *_rdi __asm__("rdi") = path;
    (void)_rdi;
    register int _rsi __asm__("rsi") = flags;
    (void)_rsi;
    __asm__ volatile (
        "movq $2, %rax\n"
        "movq $0x1FF, %rdx\n"
        "syscall\n"
    );
    int fd = _rax;
    if (fd < 0) {
        return FILE_INVALID;
    }
    return (File) {.fd = fd, .access = access};
}

static inline void file_close(File file) {
    if (!file_valid(file)) return;

    register int _rdi __asm__("rdi") = file.fd;
    (void)_rdi;
    __asm__ volatile (
        "movq $3, %rax\n"
        "syscall\n"
    );
}

static inline int file_read(File file, char *data, int count) {
    if (!file_valid(file)) return 0;
    if (file.access != FILE_ACCESS_READ) return 0;

    register int _rax __asm__("rax") = 0;
    register int _rdi __asm__("rdi") = file.fd;
    (void)_rdi;
    register void *_rsi __asm__("rsi") = (void *)data;
    (void)_rsi;
    register int _rdx __asm__("rdx") = count;
    (void)_rdx;
    __asm__ volatile (
        "syscall\n"
    );
    int result = _rax;
    return result;
}

static inline int file_write(File file, const char *data, int count) {
    if (!file_valid(file)) return 0;
    if (file.access == FILE_ACCESS_READ) return 0;

    register int _rax __asm__("rax") = 1;
    register int _rdi __asm__("rdi") = file.fd;
    (void)_rdi;
    register const void *_rsi __asm__("rsi") = (const void *)data;
    (void)_rsi;
    register int _rdx __asm__("rdx") = count;
    (void)_rdx;
    __asm__ volatile (
        "syscall\n"
    );
    int result = _rax;
    return result;
}

static inline int file_size(File file) {
    if (!file_valid(file)) return 0;

    struct stat {
        long st_dev;
        unsigned long st_ino;
        unsigned long st_nlink;
        unsigned int st_mode;
        unsigned int st_uid;
        unsigned int st_gid;
        int __pad0;
        unsigned long st_rdev;
        long st_size;
        long st_blksize;
        long st_blocks;
        long st_atime;
        unsigned long st_atimensec;
        long st_mtime;
        unsigned long st_mtimensec;
        long st_ctime;
        unsigned long st_ctimensec;
        long __glibc_reserved[3];
    } st;

    register int _rdi __asm__("rdi") = file.fd;
    (void)_rdi;
    register struct stat *_rsi __asm__("rsi") = &st;
    (void)_rsi;
    __asm__ volatile (
        "movq $5, %rax\n"
        "syscall\n"
    );
    return st.st_size;
}

#endif // _FILE_H
