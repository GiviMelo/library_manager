#include "list.h"
#include "storage.h"
#include "menu.h"

#include <stdio.h>

int main(){

	List library;
	initList(&library);

	if(!loadBooks(&library)){
		printf("Couldnt load books\n");
		freeList(&library);

		return 1;
	}

	startMenu(&library);

	if(!saveBooks(&library)) printf("Couldnt save the books into disk\n");

	printf("Next id: %d", getNewId());

	freeList(&library);

	return 0;
}
