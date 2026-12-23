#include "list.h"
#include "node.h"
#include "book.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <strings.h>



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



List findByText(List* list, char* text){
	List res;
	initList(&res);

	if(list == NULL || list->first == NULL) return res;

	Node* tmp = list->first->next;
	while(tmp != NULL){
		if(strcasestr(tmp->book.name, text) != NULL || strcasestr(tmp->book.author, text) != NULL){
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



static int compareYear(Node* a, Node* b){
	if(a->book.year < b->book.year) return -1;
	else if(a->book.year == b->book.year) return 0;
	else return 1;
}


static int compareName(Node* a, Node* b){
	return strcasecmp(a->book.name, b->book.name);
}

static int compareAuthor(Node* a, Node* b){
	return strcasecmp(a->book.author, b->book.author);
}



static Node* merge(Node* first, Node* second, int (*compare) (Node*, Node*)){
	if(first == NULL) return second;
	if(second == NULL) return first;

	if(compare(first, second) <= 0){
		first->next = merge(first->next, second, compare);
		return first;
	} else {
		second->next = merge(first, second->next, compare);
		return second;
	}
}



static Node* mergesortList(Node* head, int (*compare) (Node*, Node*)){
	if(head == NULL || head->next == NULL) return head;

	Node* second = split(head);

	head = mergesortList(head, compare);
	second = mergesortList(second, compare);

	return merge(head, second, compare);
}



// sorting calling functions

void sortByName(List* list){
	list->first->next = mergesortList(list->first->next, compareName);

	Node* tmp = list->first;
	while(tmp->next != NULL) tmp = tmp->next;

	list->last = tmp;
}

void sortByAuthor(List* list){
	list->first->next = mergesortList(list->first->next, compareAuthor);

	Node* tmp = list->first;
	while(tmp->next != NULL) tmp = tmp->next;

	list->last = tmp;
}


void sortByYear(List* list){
	list->first->next = mergesortList(list->first->next, compareYear);
	
	Node* tmp = list->first;
	while(tmp->next != NULL){
		tmp = tmp->next;
	}

	list->last = tmp;
}
