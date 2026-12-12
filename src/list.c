#include "list.h"
#include "node.h"
#include "book.h"

#include <stdio.h>
#include <stdlib.h>


// creates a new node
Node* newNode(Book b){
	Node* new = (Node*) malloc(sizeof(Node));
	if(new == NULL) return NULL;
	new->book = b;
	new->next = NULL;

	return new;
}


// initiates a new empty list (head node)
void initList(List* list){
	Book empty = {0};

	list->first = newNode(empty);
	list->last = list->first;
}


// inserts a new book at the end of the list
void insertLast(List* list, Book b){
	list->last->next = newNode(b);
	list->last = list->last->next;
}


// shows all the content on the list
void showList(List* list){
	if(list->first == NULL) return;

	Node* tmp = list->first->next;

	while(tmp != NULL){

		printf("Name of the book: %s\n", tmp->book.name);
		printf("Year of release: %d\n", tmp->book.year);

		tmp = tmp->next;
	}

	free(tmp);
}


// frees all the memory allocated by the list
void freeList(List* list){
	Node* current = list->first;
	while(current != NULL){
		Node* next = current->next;
		free(current);
		current = next;
	}
	
	list->first = list->last = NULL;
}
