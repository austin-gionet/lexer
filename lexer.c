#include "lexer.h"
#include "system.h"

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
