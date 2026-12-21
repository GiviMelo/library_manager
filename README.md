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
- `newNode`, `initList`, `insertLast`
- `findById` returns the matching node (or `NULL`)
- `findByName` and `findByAuthor` return a new `List` with every match (empty if none), which the caller frees with `freeList`
- `editBook`: replaces a book's data by id (the id itself never changes)
- `removeById`: unlinks and frees a node, keeping `last` correct
- `freeList`: frees every node, including the head
- A simple Makefile
- Checked for leaks with macOS `leaks`

**Done (Phase 2: saving to disk)**
- `saveBooks`: writes every book to `data/books/books.txt`, one per line (`id;name;author;year`)
- `loadBooks`: reads that file back into the list and skips lines that aren't valid books
- `getNewId`: returns the next book id, keeping the last one used in `data/ids/lastBookId.txt`

**Done (interactive menu, `menu.c`)**
- Show the library as a table
- Add a book (the id is assigned automatically)
- Delete a book, with a confirmation step
- Edit a book's name, author or year
- To delete or edit, you search by name or author and pick the id from the matches
- The books are loaded when the program starts and saved when you exit with `0`

**TODO**
- A menu option to just search, without deleting or editing
- Partial and case-insensitive search (names and authors must currently match exactly)
- Better input handling: typing letters where a number is expected can close the menu
- Known gap: `insertLast` and `initList` don't check whether `malloc` failed
- Phase 3: members as a second list, loans (borrow/return), sorting

## Project structure

```
library_manager/
├── include/
│   ├── book.h    # Book struct
│   ├── node.h    # Node struct
│   ├── list.h    # List struct and list function declarations
│   ├── storage.h # saveBooks / loadBooks / getNewId declarations
│   └── menu.h    # startMenu declaration
├── src/
│   ├── book.c
│   ├── node.c
│   ├── list.c    # list operations: insert, find, edit, remove, free
│   ├── storage.c # saving and loading the books, and book ids
│   ├── menu.c    # menu loop and everything shown to the user
│   └── main.c    # loads the books, starts the menu, saves on exit
├── data/
│   ├── books/
│   │   └── books.txt      # saved books
│   └── ids/
│       └── lastBookId.txt # last id used
└── Makefile
```

## Build and run

```bash
make
./library
```

Run it from the project root, because the data file paths are relative and the `data/books` and `data/ids` folders must exist. To check for memory leaks on macOS:

```bash
leaks --atExit -- ./library
```
