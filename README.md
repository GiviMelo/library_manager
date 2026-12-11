# Library Manager

A command-line library/book manager written in C.

## Purpose

I'm a CS student and this is a personal project to learn C better, mainly:

- pointers
- `malloc`/`free` and memory management
- linked lists
- multi-file C programs (`.h`/`.c` split, include guards, compiling and linking with a Makefile)

It's a work in progress, not a finished product. It also helps build my portfolio.

## Main idea

All data lives in linked lists built by hand, instead of fixed-size arrays.

- `Book`: holds the book data (`name`, `id`, `year`).
- `Node`: holds a `Book` and a `next` pointer.
- `List`: holds `first` and `last` pointers. It uses a dummy head node, so `first` always points to an empty node and the real books start at `first->next`.

## Status

**Done**
- `Book`, `Node` and `List` structs in headers
- `newNode`, `initList`, `insertLast`, `showList`
- A simple Makefile
- A `main.c` that inserts three test books and prints them

**TODO**
- Phase 1: core operations: `freeList`, search (by title/author/ID), remove, edit, and an interactive menu
- Phase 2: save the list to a file and load it back
- Phase 3: members as a second list, loans (borrow/return), sorting, freeing all memory and leak checks (`-fsanitize=address`, valgrind)

Note: `Book` has no author field yet; it will be added with search.

## Project structure

```
library_manager/
├── include/
│   ├── book.h    # Book struct
│   ├── node.h    # Node struct
│   └── list.h    # List struct and list function declarations
├── src/
│   ├── book.c
│   ├── node.c
│   ├── list.c    # newNode, initList, insertLast, showList
│   └── main.c
└── Makefile
```

## Build and run

```bash
make
./library
```
