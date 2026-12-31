#ifndef _FILE_H
#define _FILE_H

typedef int File;

typedef enum {
    FILE_OPEN_READ = 0,
    FILE_OPEN_WRITE = 1 << 0,
    FILE_OPEN_CREATE = 1 << 1,
    FILE_OPEN_APPEND = 1 << 2,
} File_Open_Flags;

static const File FILE_STDIN = 0;
static const File FILE_STDOUT = 1;
static const File FILE_STDERR = 2;

static inline int file_valid(File file) {
    return file >= 0; 
}

static inline File file_open(const char *path, File_Open_Flags open_flags) {
    int flags;

    if ((open_flags & FILE_OPEN_WRITE) > 0) {
        flags = 1;
        if ((open_flags & FILE_OPEN_APPEND) > 0) {
            flags |= 1024;
        } else {
            flags |= 512;
        }
    } else {
        flags = 0;
        if ((open_flags & FILE_OPEN_APPEND) > 0) return -1;
    }
    if ((open_flags & FILE_OPEN_CREATE) > 0) flags |= 64;

    File file;
    __asm__ (
        "movq $2, %%rax\n"
        "movq %1, %%rdi\n"
        "movl %2, %%esi\n"
        "movl $0x1A4, %%edx\n"
        "syscall\n"
        "movl %%eax, %0\n"
        : "=r" (file)
        : "r" (path), "r" (flags)
        : "rax", "rdi", "rsi", "rdx", "cc"
    );
    if (file < 0) return -1;
    return file;
}

static inline void file_close(File file) {
    if (!file_valid(file)) return;
    __asm__ (
        "movq $3, %%rax\n"
        "movl %0, %%edi\n"
        "syscall\n"
        :
        : "r" (file)
        : "rax", "rdi", "cc"
    );
}

static inline int file_read(File file, char *data, int count) {
    if (!file_valid(file)) return 0;

    int result;
    __asm__ (
        "movq $0, %%rax\n"
        "movl %1, %%edi\n"
        "movq %2, %%rsi\n"
        "movl %3, %%edx\n"
        "syscall\n"
        "movl %%eax, %0\n"
        : "=r" (result)
        : "r" (file), "r" (data), "r" (count)
        : "rax", "rdi", "rsi", "rdx", "cc"
    );
    return result;
}

static inline int file_write(File file, const char *data, int count) {
    if (!file_valid(file)) return 0;

    int result;
    __asm__ (
        "movq $1, %%rax\n"
        "movl %1, %%edi\n"
        "movq %2, %%rsi\n"
        "movl %3, %%edx\n"
        "syscall\n"
        "movl %%eax, %0\n"
        : "=r" (result)
        : "r" (file), "r" (data), "r" (count)
        : "rax", "rdi", "rsi", "rdx", "cc"
    );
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

    __asm__ (
        "movq $5, %%rax\n"
        "movq %0, %%rdi\n"
        "movq %1, %%rsi\n"
        "syscall\n"
        :
        : "r" (file), "r" (&st)
        : "rax", "rdi", "rsi", "cc"
    );
    return st.st_size;
}

#endif // _FILE_H
