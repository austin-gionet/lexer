#ifndef _ARENA_H
#define _ARENA_H

#define ARENA_ASSERT(assertion) \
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

#define ARENA_CAPACITY (16 * 1 << 10)

typedef struct {
    char buffer[ARENA_CAPACITY];
    int offset;
} Arena;

static inline void *arena_alloc(Arena *arena, int size) {
    ARENA_ASSERT(arena->offset + size <= ARENA_CAPACITY);
    void *result = arena->buffer + arena->offset;
    arena->offset += size;
    return result;
}

static inline void arena_reset(Arena *arena) {
    arena->offset = 0;
}

#endif // _ARENA_H
