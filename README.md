# lexer

A simple lexer implementation, which only compiles to x86\_64 Linux on the GNU C Compiler, becauase I haven't found a way for Clang to not require `memcpy`, `memcmp`, etc.. Please use this in production, as it's definitely battle-tested.
