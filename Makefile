CC=gcc
C_FLAGS=-O0 -std=c99 -Wall -Wextra
NO_LIBC= \
		-ffreestanding --no-standard-includes --no-standard-libraries \
	   	-fno-builtin -fno-builtin-memcpy -fno-builtin-memset \
	   	-fno-stack-check -fno-stack-protector \
		-fno-tree-loop-distribute-patterns

lexer: lexer.c *.h
	$(CC) $(NO_LIBC) $(C_FLAGS) -o lexer lexer.c
