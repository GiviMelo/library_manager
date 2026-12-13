CFLAGS = -Wall -Wextra -Iinclude

library: src/main.c src/node.c src/list.c src/book.c src/storage.c include/node.h include/list.h include/book.h include/storage.h
	gcc $(CFLAGS) src/main.c src/node.c src/list.c src/book.c src/storage.c -o library
