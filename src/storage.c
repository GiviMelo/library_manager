#include "storage.h"


#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>


static const char booksPath[] = "data/books/books.txt";
static const char lastIdPath[] = "data/ids/lastBookId.txt";


bool saveBooks(List* list){
	if(list == NULL || list->first == NULL){
		printf("Empty list\n");
		return false;
	}

	FILE* file;
	file = fopen(booksPath, "w");

	if(file == NULL){
		printf("Error managing the file\n");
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


bool loadBooks(List* list){
	if(list == NULL || list->first == NULL) {
		printf("Invalid list\n");
		return false;
	}

	FILE* file;
	file = fopen(booksPath, "r");

	if(file == NULL){
		printf("Error managing the file\n");
		return false;
	}

	

	char buffer[200];

	while(fgets(buffer, sizeof(buffer), file) != NULL){
		
		Book newBook;

		if(sscanf(buffer, "%d;%49[^;];%49[^;];%d", &newBook.id, newBook.name, newBook.author, &newBook.year) == 4){
			insertLast(list, newBook);
		}
	}


	fclose(file);

	return true;
}


static bool saveLastId(int newId){
	FILE* file;
	file = fopen(lastIdPath, "w");
	if(file == NULL){
		return false;
	}

	fprintf(file, "%d", newId);

	fclose(file);

	return true;
}


static int readLastId(){
	FILE* file;
	file = fopen(lastIdPath, "r");
	if(file == NULL){
		printf("Error opening the file\n");
		return -1;
	}

	
	int lastId = -1;
	char buffer[16];
	fgets(buffer, sizeof(buffer), file);
	sscanf(buffer, "%d", &lastId);

	fclose(file);

	return lastId;
}


int getNewId(void){
	int oldId = readLastId();
	if(oldId < 0){
		printf("Error reading the id\n");
		return -1;
	}

	int newId = oldId + 1;

	if(saveLastId(newId) == false){
		printf("Error saving the new id\n");
		return -1;
	}

	return newId;
}

