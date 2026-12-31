#ifndef _ARENA_H
#define _ARENA_H

#define ARENA_ASSERT(assertion) \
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
