#ifndef LIST_H
#define LIST_H


#include "book.h"
#include "node.h"

#include <stdbool.h>

// defines the struct
typedef struct List{
	Node* first;
	Node* last;
} List;


// creates a new node
Node* newNode(Book b);


// initiates a new list with both first and last pointing to the head node 
void initList(List* list);

// inserts a new node on the end of the list
void insertLast(List* list, Book b);


// frees the memory used by the list
void freeList(List* list);


// searches a book by its name
// bool searchListByName(List* list, char* name);


// searches a book by its id
// bool searchListById(List* list, int id);


// searches a book by its id AND returns the respective node (if found) or NULL
Node* findById(List* list, int id);


// searches a book by its name AND returns a new list containing every matching result (if found) or an empty list
List findByName(List* list, char* name);


// searches a book by its author AND returns a new list containing every matching result (if found) or and empty list
List findByAuthor(List* list, char* author);


// searches a book by a text entry and returns a list containing every matching result either in the name of the author (if found) or an empty list
List findByText(List*, char*);


// deletes a book from the list (indexed by id)
bool removeById(List* list, int id);


// edit a book and uptade the respective node with the new info
bool editBook(List*, int, Book);


// sorts a book list by year using mergesort
void sortByYear(List*);

void sortByName(List*);

void sortByAuthor(List*);

#endif
