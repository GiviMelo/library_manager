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




// searches a book by its id AND returns the respective node (if found) or NULL
Node* findById(List* list, int id){
	if(list->first == NULL) return NULL;

	Node* tmp;
	for(tmp = list->first->next; tmp != NULL && id != tmp->book.id; tmp = tmp->next);
	return tmp;
}


// searches a book by its name AND returns the respective node (if found) or NULL
List findByName(List* list, char* name){
	List res;
	initList(&res);

	if(list == NULL || list->first == NULL) return res; // empty list

	Node* tmp = list->first->next;
	while(tmp != NULL){

		if(strstr(tmp->book.name, name) != NULL){
			insertLast(&res, tmp->book);
		}

		tmp = tmp->next;
	}

	return res;
}



List findByAuthor(List* list, char* author){
	List res;
	initList(&res);

	if(list == NULL || list->first == NULL) return res; // empty list

	Node* tmp = list->first->next;
	while(tmp != NULL){
		
		if(strstr(tmp->book.author, author) != NULL){
			insertLast(&res, tmp->book);
		}

		tmp = tmp->next;
	}
	
	return res;
}




// deletes a book from the list (by id)
bool removeById(List* list, int id){
	if(list != NULL){
		if(list->first == NULL) return false;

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
		if(list->first == NULL) return false;

		Node* tmp = findById(list, id);
		
		if(tmp == NULL) return false;

		tmp->book = updated;
		tmp->book.id = id;

		return true;
	}

	return false;
}











