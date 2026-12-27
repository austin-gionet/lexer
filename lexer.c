#include "file.h"
#include "lexer.h"

#define return_defer(value) \
    do { \
        result = (value); \
        goto defer; \
    } while (0)

#define SOURCE_CAPACITY (16 * 1 << 10)

void _start() {
    int result = 0;

    const char *path = "./lexer.config";
    File file = file_open(path, FILE_OPEN_READ);
    if (!file_valid(file)) {
        print("Couldn't open `{s}`.\n", path, cstring_count(path));
        return_defer(1);
    }

    char source_data[SOURCE_CAPACITY];
    int source_count = file_read(file, source_data, SOURCE_CAPACITY);

    print("{s}\n", source_data, source_count);

    String source = {source_data, source_count};
    Lexer lexer = lexer_new(source);
    Arena arena;
    arena.offset = 0;
    Token token;
    for (;;) {
        token = lexer_next(&lexer, &arena);
        if (token.type == TOKEN_END_OF_FILE) break;
        token_print(token);
    }

defer:
    file_close(file);
    exit(result);
}
