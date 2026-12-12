#include "node.h"
#include "book.h"
#include "list.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

int main(){

	Book a = {"Livro1", 1, 1900};
	Book b = {"Livro2", 2, 1950};
	Book c = {"Livro3", 3, 2000};
	Book d = {"Livro4", 4, 2010};

	List list;
	initList(&list);

	// ---- initList ----
	assert(list.first != NULL);
	assert(list.first == list.last);       // empty list: last is the dummy head
	assert(list.first->next == NULL);

	// ---- insertLast ----
	insertLast(&list, a);
	insertLast(&list, b);
	insertLast(&list, c);
	assert(list.last->book.id == 3);
	assert(list.first->next->book.id == 1);

	showList(&list);

	// ---- findById ----
	Node* n = findById(&list, 2);
	assert(n != NULL);
	assert(strcmp(n->book.name, "Livro2") == 0);
	assert(findById(&list, 99) == NULL);

	// ---- findByName ----
	n = findByName(&list, "Livro3");
	assert(n != NULL);
	assert(n->book.id == 3);
	assert(findByName(&list, "Nao existe") == NULL);

	// ---- editBook ----
	Book edited = {"Livro2 editado", 77, 2001};   // id 77 must be ignored
	assert(editBook(&list, 2, edited) == true);
	n = findById(&list, 2);
	assert(n != NULL);
	assert(strcmp(n->book.name, "Livro2 editado") == 0);
	assert(n->book.year == 2001);
	assert(n->book.id == 2);                      // id kept
	assert(findById(&list, 77) == NULL);
	assert(editBook(&list, 99, edited) == false);

	// ---- removeById: tail ----
	assert(removeById(&list, 3) == true);
	assert(findById(&list, 3) == NULL);
	assert(list.last->book.id == 2);              // last moved back

	// insert after removing the tail (last must be valid)
	insertLast(&list, d);
	assert(list.last->book.id == 4);
	assert(list.first->next->next->next == list.last);

	// ---- removeById: missing id ----
	assert(removeById(&list, 99) == false);

	// ---- removeById: head (first real book) ----
	assert(removeById(&list, 1) == true);
	assert(findById(&list, 1) == NULL);
	assert(list.first->next->book.id == 2);

	// ---- removeById: everything, then insert again ----
	assert(removeById(&list, 2) == true);
	assert(removeById(&list, 4) == true);
	assert(list.first->next == NULL);
	assert(list.last == list.first);              // empty again
	insertLast(&list, a);
	assert(list.last->book.id == 1);
	assert(list.first->next == list.last);

	showList(&list);

	// ---- freeList ----
	freeList(&list);
	assert(list.first == NULL);
	assert(list.last == NULL);

	printf("All tests passed\n");

	return 0;
}
