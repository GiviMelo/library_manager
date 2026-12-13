#include "storage.h"


#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>


static const char path[] = "data/books.txt";

bool saveBooks(List* list){
	if(list == NULL || list->first == NULL){
		printf("Empty list");
		return false;
	}

	FILE* file;
	file = fopen(path, "w");

	if(file == NULL){
		printf("Error managing the file");
		return false;
	}

	

	
	Node* tmp = list->first->next;
	while(tmp != NULL){

		fprintf(file, "%d;%s;%s;%d\n", tmp->book.id, tmp->book.name, tmp->book.author, tmp->book.year);

		tmp = tmp->next;
	}

	fclose(file);

	return true;
}
