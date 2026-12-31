#ifndef _BASIC_H
#define _BASIC_H

#define ASSERT(assertion) \
    do { \
        if (!(assertion)) { \
            const char message[] = "Assertion `" #assertion "` failed.\n"; \
            __asm__ ( \
                "movq $1, %%rax\n" \
                "movq $2, %%rdi\n" \
                "movq %0, %%rsi\n" \
                "movq %1, %%rdx\n" \
                "syscall\n" \
                "movq $60, %%rax\n" \
                "movq $0xFF, %%rdi\n" \
                "syscall\n" \
                : \
                : "r" (message), "r" (sizeof(message) - 1) \
                : "rax", "rdi", "cc" \
            ); \
        } \
    } while (0)

static inline void print(const char *format, ...) {
    char buffer[4 * 1 << 10];
    int length = 0;

    __builtin_va_list list;
    __builtin_va_start(list, format);
    for (int i = 0; format[i] != 0; i++) {
        if (format[i] != '{') {
            buffer[length++] = format[i];
            continue;
        }
        i++;
        if (format[i] == '{') {
            buffer[length++] = '{';
            continue;
        }

        switch (format[i]) {
        case 'i': {
            int input = __builtin_va_arg(list, int);

            if (input == 0) {
                buffer[length++] = '0';
                break;
            }

            if (input < 0) {
                input = -input;
                buffer[length++] = '-';
            }

            int digit_count = 0;
            for (int i = input; i > 0; i /= 10) digit_count++;

            for (int i = digit_count - 1; i >= 0; i--) {
                int factor = 1;
                for (int j = 0; j < i; j++) factor *= 10;
                char digit = '0' + input / factor % 10;
                buffer[length++] = digit;
            }
        } break;

        case 'b': {
            int input = __builtin_va_arg(list, int);
            const char *string = (input)
                ? "true"
                : "false";
            for (int i = 0; string[i] != 0; i++) {
                buffer[length++] = string[i];
            }
        } break;

        case 'c': {
            char input = (char)__builtin_va_arg(list, int);
            buffer[length++] = input;
        } break;

        case 's': {
            const char *input = __builtin_va_arg(list, const char *);
            int input_length = __builtin_va_arg(list, int);

            for (int i = 0; i < input_length; i++) {
                buffer[length++] = input[i];
            }
        } break;

        default: ASSERT(0 && "Invalid format; expected `{i}`, `{b}`, `{c}`, or `{s}`.");
        }

        i++;
        ASSERT(format[i] == '}' && "Invalid format; must enclose curly brackets: `{?}`.");
    }
    __builtin_va_end(list);

    __asm__ (
        "movq $1, %%rax\n"
        "movl $1, %%edi\n"
        "movq %0, %%rsi\n"
        "movl %1, %%edx\n"
        "syscall\n"
        : 
        : "r" (buffer), "r" (length)
        : "rax", "rdi", "rsi", "rdx", "cc"
    );
}

static inline void exit(int status) {
    (void)status;
    __asm__ (
        "movq $60, %%rax\n"
        "movl %0, %%edi\n"
        "syscall\n"
        :
        : "r" (status)
        : "rax", "rdi", "cc"
    );
    for (;;) {}
}

static inline void copy(void *to, const void *from, int count) {
    for (int i = 0; i < count; i++) {
        *(char *)(to + i) = *(const char *)(from + i);
    }
}

#endif // _BASIC_H
