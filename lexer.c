#include "file.h"
#include "lexer.h"

#define return_defer(value) \
    do { \
        result = (value); \
        goto defer; \
    } while (0)

static inline _Noreturn void exit(int status) {
    (void)status;
    __asm__ volatile (
        "movq $60, %rax\n"
        "syscall\n"
    );
    for (;;) {}
}

#define FILE_CAPACITY (16 * 1 << 10)

void _start() {
    int result = 0;

    const char *path = "./lexer.config";
    File file = file_open(path, FILE_ACCESS_READ, 0);
    if (!file_valid(file)) {
        print("Couldn't open `{s}`.\n", path, cstring_count(path));
        return_defer(1);
    }
    print("Opened `{s}`.\n", path, cstring_count(path));

    char file_data[FILE_CAPACITY];
    int read_count = file_read(file, file_data, FILE_CAPACITY);

    String source = {file_data, read_count};
    print("{s}\n", source.data, source.count);

    Lexer lexer = lexer_new(source);
    Token token;
    for (;;) {
        token = lexer_next(&lexer);
        if (token.type == TOKEN_END_OF_FILE) break;
        token_print(token);
    }

defer:
    file_close(file);
    exit(result);
}
