#ifndef _BASIC_H
#define _BASIC_H

#define ASSERT(assertion) \
    do { \
        if (!(assertion)) { \
            register const char *_rsi __asm__("rsi") = "Assertion `" #assertion "` failed.\n"; \
            (void)_rsi; /* To avoid the compiler from complaining */ \
            \
            register int _rdx __asm__("rdx") = sizeof("Assertion `" #assertion "` failed.\n") - 1; \
            (void)_rdx; \
            \
            __asm__ volatile ( \
                "movq $1, %rax\n" \
                "movq $2, %rdi\n" \
                "syscall\n" \
                \
                "movq $60, %rax\n" \
                "movq $0xFF, %rdi\n" \
                "syscall\n" \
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

    register const char *_rsi __asm__("rsi") = buffer;
    (void)_rsi;

    register int _rdx __asm__("rdx") = length;
    (void)_rdx;

    __asm__ volatile (
        "movq $1, %rax\n"
        "movq $1, %rdi\n"
        "syscall\n"
    );
}

static inline _Noreturn void exit(int status) {
    (void)status;
    __asm__ volatile (
        "movq $60, %rax\n"
        "syscall\n"
    );
    for (;;) {}
}

static inline void copy(void *to, const void *from, int count) {
    for (int i = 0; i < count; i++) {
        *(char *)(to + i) = *(const char *)(from + i);
    }
}

#endif // _BASIC_H
