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


// searches a book by its name AND returns a list containing every match (if found) or NULL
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




// ======================================================================================================
// ======================================================================================================
// SORTING


// MERGESORT 
static Node* split(Node* node){
	Node* fast = node;
	Node* slow = node;

	while(fast != NULL && fast->next != NULL){
		fast = fast->next->next;
		if(fast != NULL){
			slow = slow->next;
		}
	}

	Node* tmp = slow->next;
	slow->next = NULL;

	return tmp;
}


// mergesort year aux functions
static Node* mergeYear(Node* head, Node* second){
	if(head == NULL) return second;
	if(second == NULL) return head;

	if(head->book.year <= second->book.year){
		head->next = mergeYear(head->next, second);

		return head;
	} else {
		second->next = mergeYear(head, second->next);

		return second;
	}
}

static Node* mergesortYear(Node* head){
	
	// empty list
	if(head == NULL || head->next == NULL){
		return head;
	}

	
	Node* second = split(head);

	head = mergesortYear(head);
	second = mergesortYear(second);

	return mergeYear(head, second);
}



// mergesort name aux functions
static Node* mergeName(Node* first, Node* second){
	if(first == NULL) return second;
	if(second == NULL) return first;

	if(strcmp(first->book.name, second->book.name) <= 0){
		first->next = mergeName(first->next, second);

		return first;
	} else {
		second->next = mergeName(first, second->next);

		return second;
	}
}

static Node* mergesortName(Node* head){
	if(head == NULL || head->next == NULL) return head;

	Node* second = split(head);

	head = mergesortName(head);
	second = mergesortName(second);

	return mergeName(head, second);
}

// mergesort author aux functions
static Node* mergeAuthor(Node* first, Node* second){
	if(first == NULL) return second;
	if(second == NULL) return first;

	if(strcmp(first->book.author, second->book.author) <= 0){
		first->next = mergeAuthor(first->next, second);

		return first;
	} else {
		second->next = mergeAuthor(first, second->next);

		return second;
	}
}

static Node* mergesortAuthor(Node* head){
	if(head == NULL || head->next == NULL) return head;

	Node* second = split(head);

	head = mergesortAuthor(head);
	second = mergesortAuthor(second);

	return mergeAuthor(head, second);
}



// sorting calling functions

void sortByName(List* list){
	list->first->next = mergesortName(list->first->next);

	Node* tmp = list->first;
	while(tmp->next != NULL) tmp = tmp->next;

	list->last = tmp;
}

void sortByAuthor(List* list){
	list->first->next = mergesortAuthor(list->first->next);

	Node* tmp = list->first;
	while(tmp->next != NULL) tmp = tmp->next;

	list->last = tmp;
}


// sorts a book list by year using mergesort
void sortByYear(List* list){
	list->first->next = mergesortYear(list->first->next);
	
	Node* tmp = list->first;
	while(tmp->next != NULL){
		tmp = tmp->next;
	}

	list->last = tmp;
}
