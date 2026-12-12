#include "node.h"
#include "book.h"
#include "list.h"

#include <stdio.h>
#include <stdlib.h>

int main(){

	Book a = {"Livro1", 1, 1900};
	Book b = {"Livro2", 2, 1950};
	Book c = {"Livro3", 3, 2000};

	List list;
	initList(&list);

	insertLast(&list, a);
	insertLast(&list, b);
	insertLast(&list, c);

	showList(&list);

	freeList(&list);

	return 0;
}
