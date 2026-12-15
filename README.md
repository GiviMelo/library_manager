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

- `Book`: holds the book data (`name`, `id`, `year`, `author`).
- `Node`: holds a `Book` and a `next` pointer.
- `List`: holds `first` and `last` pointers. It uses a dummy head node, so `first` always points to an empty node and the real books start at `first->next`.

## Status

**Done (Phase 1: core list operations)**
- `Book`, `Node` and `List` structs in headers
- `newNode`, `initList`, `insertLast`, `showList`
- `findById` returns the matching node (or `NULL`)
- `findByName` and `findByAuthor` return a new `List` with every match (empty if none), which the caller frees with `freeList`
- `editBook`: replaces a book's data by id (the id itself never changes)
- `removeById`: unlinks and frees a node, keeping `last` correct
- `freeList`: frees every node, including the head
- A simple Makefile
- Checked for leaks with macOS `leaks`

**Done (Phase 2: saving to disk)**
- `saveBooks`: writes every book to `data/books.txt`, one per line (`id;name;author;year`)
- `loadBooks`: reads that file back into the list and skips lines that aren't valid books

**TODO**
- Known gap: `insertLast` and `initList` don't check whether `malloc` failed
- Interactive menu (`menu.c`)
- Phase 3: members as a second list, loans (borrow/return), sorting

## Project structure

```
library_manager/
├── include/
│   ├── book.h    # Book struct
│   ├── node.h    # Node struct
│   ├── list.h    # List struct and list function declarations
│   └── storage.h # saveBooks / loadBooks declarations
├── src/
│   ├── book.c
│   ├── node.c
│   ├── list.c    # list operations: insert, show, find, edit, remove, free
│   ├── storage.c # saving the list to disk and loading it back
│   └── main.c    # loads the saved books, runs the list functions and saves again
├── data/
│   └── books.txt # saved books (created by saveBooks)
└── Makefile
```

## Build and run

```bash
make
./library
```

Run it from the project root, because the save file path (`data/books.txt`) is relative and the `data` folder must exist. To check for memory leaks on macOS:

```bash
leaks --atExit -- ./library
```
