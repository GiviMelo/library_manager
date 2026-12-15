#include "list.h"
#include "storage.h"


#include <stdio.h>

int main(){

	// name, id, year, author
	//Book casmurro = {"Dom Casmurro", 1, 1899, "Machado de Assis"};
	//Book brasCubas = {"Memorias Postumas de Bras Cubas", 2, 1881, "Machado de Assis"};
	//Book vidasSecas = {"Vidas Secas", 3, 1938, "Graciliano Ramos"};
	//Book orwell = {"1984", 4, 1949, "George Orwell"};
	//Book casmurroNew = {"Dom Casmurro", 5, 2008, "Machado de Assis"};   // a newer edition

	List library;
	initList(&library);

	if(loadBooks(&library) == false) {
		printf("Couldnt load books\n");

		return 1;

	}

	//insertLast(&library, casmurro);
	//insertLast(&library, brasCubas);
	//insertLast(&library, vidasSecas);
	//insertLast(&library, orwell);
	//insertLast(&library, casmurroNew);

	//printf("=== All books ===\n");
	//showList(&library);


	//printf("\n=== Find by id: 3 ===\n");
	//Node* found = findById(&library, 3);
	//if(found != NULL) printf("%s, by %s\n", found->book.name, found->book.author);
	//else printf("No book with that id\n");


	//printf("\n=== Find by name: Dom Casmurro ===\n");
	//List byName = findByName(&library, "Dom Casmurro");
	//if(byName.first->next == NULL) printf("No book with that name\n");
	//showList(&byName);
	//freeList(&byName);


	//printf("\n=== Find by author: Machado de Assis ===\n");
	//List byAuthor = findByAuthor(&library, "Machado de Assis");
	//if(byAuthor.first->next == NULL) printf("No book by that author\n");
	//showList(&byAuthor);
	//freeList(&byAuthor);


	//printf("\n=== Find by author: Clarice Lispector ===\n");
	//List missing = findByAuthor(&library, "Clarice Lispector");
	//if(missing.first->next == NULL) printf("No book by that author\n");
	//showList(&missing);
	//freeList(&missing);


	//printf("\n=== Edit book 4 ===\n");
	//Book animalFarm = {"Animal Farm", 4, 1945, "George Orwell"};
	//if(editBook(&library, 4, animalFarm)) printf("Book 4 updated\n");
	//else printf("No book with that id\n");


	//printf("\n=== Remove book 2 ===\n");
	//if(removeById(&library, 2)) printf("Book 2 removed\n");
	//else printf("No book with that id\n");


	//printf("\n=== All books after the changes ===\n");
	showList(&library);

	if(!saveBooks(&library)) printf("Couldnt save the books into disk\n");

	freeList(&library);

	return 0;
}
