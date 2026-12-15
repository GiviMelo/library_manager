CFLAGS = -Wall -Wextra -Iinclude

library: src/main.c src/node.c src/list.c src/book.c src/storage.c src/menu.c include/node.h include/list.h include/book.h include/storage.h include/menu.h
	gcc $(CFLAGS) src/main.c src/node.c src/list.c src/book.c src/storage.c src/menu.c -o library
