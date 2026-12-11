#ifndef NODE_H
#define NODE_H


#include "book.h"


typedef struct Node{
	Book book;
	struct Node *next;
} Node;


#endif
