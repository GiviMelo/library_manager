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

**Done (Phase 1: core list operations)**
- `Book`, `Node` and `List` structs in headers
- `newNode`, `initList`, `insertLast`, `showList`
- `findById` and `findByName`, which return the matching node (or `NULL`)
- `editBook`: replaces a book's data by id (the id itself never changes)
- `removeById`: unlinks and frees a node, keeping `last` correct
- `freeList`: frees every node, including the head
- A simple Makefile
- A `main.c` with `assert` tests for every function, checked for leaks with macOS `leaks`

**TODO**
- Known gap: `insertLast` and `initList` don't check whether `malloc` failed
- Search by author (`Book` has no author field yet)
- Interactive menu (`menu.c`)
- Phase 2: save the list to a file and load it back (`storage.c`)
- Phase 3: members as a second list, loans (borrow/return), sorting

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
│   ├── list.c    # list operations: insert, show, find, edit, remove, free
│   └── main.c    # tests for every list function
└── Makefile
```

## Build and run

```bash
make
./library
```

`./library` runs the tests and prints `All tests passed` if everything works. To check for memory leaks on macOS:

```bash
leaks --atExit -- ./library
```
