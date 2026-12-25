CC=gcc
C_FLAGS=-std=c99 -Wall -Wextra
NO_LIBC= \
		-ffreestanding -nostdinc -nostdlib \
	   	-fno-builtin -fno-builtin-memcpy -fno-builtin-memset \
	   	-fno-stack-check -fno-stack-protector \
		-fno-tree-loop-distribute-patterns

lexer: lexer.c \
	arena.h lexer.h print.h system.h text.h
	$(CC) $(NO_LIBC) $(C_FLAGS) -o lexer lexer.c
