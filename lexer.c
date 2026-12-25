#include "lexer.h"

_Noreturn void exit(int status) {
    (void)status;
    __asm__ volatile (
        "movq $60, %rax\n"
        "syscall\n"
    );
    for (;;) {}
}

int read(int file, const void *data, int count) {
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

int write(int file, const void *data, int count) {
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

int open(const char *path, int flags, int mode) {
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

int close(int file) {
    (void)file;
    __asm__ volatile (
        "movq $3, %rax\n"
        "syscall\n"
    );
    register int _rax __asm__("rax");
    return _rax;
}

const char *path = "./source";

int read_entire_file(const char *path, void *data, int count) {
    int file = open(path, 0, 0777);
    if (file < 0) return -1;
    int result = read(file, data, count);
    close(file);
    return result;
}

void _start() {
    char source_data[4 * 1 << 10];

    int count = read_entire_file(path, source_data, sizeof(source_data));
    if (count < 0) {
        print("Couldn't read \"{s}\".\n", path, cstring_count(path));
        exit(1);
    }

    String source = {source_data, count};

    Lexer l = lexer_new(source);

    Token token;
    for (;;) {
        token = lexer_next(&l);
        if (token.type == TOKEN_END_OF_FILE) break;
        print_token(token);
    }

    exit(0);
}
