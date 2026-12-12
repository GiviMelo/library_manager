#include "list.h"
#include "node.h"
#include "book.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>



// ======================================================================================================
// ======================================================================================================
// BASIC LIST FUNCTIONS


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


// ======================================================================================================
// ======================================================================================================
// FUNCTIONS THAT MODIFIES THE LIST


// searches a book by its name
//bool searchListByName(List* list, char* name){
//	Node* tmp;
//	for(tmp = list->first->next; tmp != NULL && (strcmp(tmp->book.name, name) != 0); tmp = tmp->next);
//	return (tmp != NULL);
//}


// searches a book by its id
//bool searchListById(List* list, int id){
//	Node* tmp;
//	for(tmp = list->first->next; tmp != NULL && id != tmp->book.id; tmp = tmp->next);
//	return (tmp != NULL);
//}


// searches a book by its id AND returns the respective node (if found) or NULL
Node* findById(List* list, int id){
	Node* tmp;
	for(tmp = list->first->next; tmp != NULL && id != tmp->book.id; tmp = tmp->next);
	return tmp;
}


// searches a book by its name AND returns the respective node (if found) or NULL
Node* findByName(List* list, char* name){
	Node* tmp;
	for(tmp = list->first->next; tmp != NULL && (strcmp(name, tmp->book.name) != 0); tmp = tmp->next);
	return tmp;
}


// deletes a book from the list (by id)
bool removeById(List* list, int id){
	if(list != NULL){
		Node* prev = list->first;
		Node* curr = prev->next;

		while(curr != NULL && curr->book.id != id){
			prev = curr;
			curr = curr->next;
		}
		
		if(curr == NULL) return false;
		
		if(curr == list->last) list->last = prev;
		prev->next = curr->next;
		free(curr);

		return true;
	}

	return false;
}


// edit a book (indexed by id)
bool editBook(List* list, int id, Book updated){
	if(list != NULL){
		Node* tmp = findById(list, id);
		
		if(tmp == NULL) return false;

		tmp->book = updated;
		tmp->book.id = id;

		return true;
	}

	return false;
}











