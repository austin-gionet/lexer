#ifndef _SYSTEM_H
#define _SYSTEM_H

static inline _Noreturn void exit(int status) {
    (void)status;
    __asm__ volatile (
        "movq $60, %rax\n"
        "syscall\n"
    );
    for (;;) {}
}

static inline int read(int file, const void *data, int count) {
    (void)file;
    (void)data;
    (void)count;
    __asm__ volatile (
        "movq $0, %rax\n"
        "syscall\n"
    );
    register int _rax __asm__("rax");
    return _rax;
}

static inline int write(int file, const void *data, int count) {
    (void)file;
    (void)data;
    (void)count;
    __asm__ volatile (
        "movq $1, %rax\n"
        "syscall\n"
    );
    register int _rax __asm__("rax");
    return _rax;
}

static inline int open(const char *path, int flags, int mode) {
    (void)path;
    (void)flags;
    (void)mode;
    __asm__ volatile (
        "movq $2, %rax\n"
        "syscall\n"
    );
    register int _rax __asm__("rax");
    return _rax;
}

static inline int close(int file) {
    (void)file;
    __asm__ volatile (
        "movq $3, %rax\n"
        "syscall\n"
    );
    register int _rax __asm__("rax");
    return _rax;
}

#endif // _SYSTEM_H
