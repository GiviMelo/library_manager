CFLAGS = -Wall -Wextra -Iinclude

library: src/main.c src/node.c src/list.c src/book.c include/node.h include/list.h include/book.h
	gcc $(CFLAGS) src/main.c src/node.c src/list.c src/book.c -o library
