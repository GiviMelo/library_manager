/* ==========================================================================
   PREVIOUS MAIN (commented out, kept as it was)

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

   ========================================================================== */



// ==========================================================================
// TESTS: save and load the library to/from data/books.txt, then the menu.
//
// The real data/books.txt is renamed to data/books.bak at the start and put
// back at the end, so the tests can overwrite the file freely.
//
// Run:  ./library                    (type 1 to show the books, 0 to leave the menu)
//       printf '1\n7\n0\n' | ./library
// ==========================================================================

#include "list.h"
#include "storage.h"
#include "menu.h"

#include <stdio.h>

int main(){

	// back up the real save file
	int hadBackup = (rename("data/books.txt", "data/books.bak") == 0);

	// name, id, year, author
	Book casmurro = {"Dom Casmurro", 1, 1899, "Machado de Assis"};
	Book brasCubas = {"Memorias Postumas de Bras Cubas", 2, 1881, "Machado de Assis"};
	Book vidasSecas = {"Vidas Secas", 3, 1938, "Graciliano Ramos"};
	Book orwell = {"1984", 4, 1949, "George Orwell"};
	Book casmurroNew = {"Dom Casmurro", 5, 2008, "Machado de Assis"};   // a newer edition

	List library;
	initList(&library);

	insertLast(&library, casmurro);
	insertLast(&library, brasCubas);
	insertLast(&library, vidasSecas);
	insertLast(&library, orwell);
	insertLast(&library, casmurroNew);


	printf("=== Test 1: save the library (expected: Saved) ===\n");
	if(saveBooks(&library)) printf("Saved\n");
	else printf("Could not save\n");


	printf("\n=== Test 2: content of data/books.txt (expected: 5 lines, id;name;author;year) ===\n");
	FILE* file = fopen("data/books.txt", "r");
	if(file != NULL){
		char line[200];
		while(fgets(line, sizeof(line), file) != NULL) printf("%s", line);
		fclose(file);
	}
	else printf("Could not open the file\n");


	printf("\n=== Test 3: load into a new list (expected: the same 5 books) ===\n");
	List loaded;
	initList(&loaded);
	if(loadBooks(&loaded)) printf("Loaded\n");
	else printf("Could not load\n");
	showBooks(&loaded);


	printf("\n=== Test 4: change the loaded list, save, load again ===\n");
	printf("(expected: book 1 gone, book 4 is Animal Farm, Capitaes da Areia at the end)\n");
	Book animalFarm = {"Animal Farm", 4, 1945, "George Orwell"};
	Book capitaes = {"Capitaes da Areia", 6, 1937, "Jorge Amado"};
	editBook(&loaded, 4, animalFarm);
	removeById(&loaded, 1);
	insertLast(&loaded, capitaes);
	if(!saveBooks(&loaded)) printf("Could not save\n");

	List reloaded;
	initList(&reloaded);
	if(!loadBooks(&reloaded)) printf("Could not load\n");
	showBooks(&reloaded);


	printf("\n=== Test 5: searches on the reloaded list ===\n");
	printf("find by id 3 (expected: Vidas Secas): ");
	Node* found = findById(&reloaded, 3);
	if(found != NULL) printf("%s\n", found->book.name);
	else printf("Not found\n");

	printf("find by id 1 (expected: not found, it was removed): ");
	found = findById(&reloaded, 1);
	if(found != NULL) printf("%s\n", found->book.name);
	else printf("Not found\n");

	printf("find by name \"Dom Casmurro\" (expected: only the 2008 edition):\n");
	List byName = findByName(&reloaded, "Dom Casmurro");
	if(byName.first->next == NULL) printf("No book with that name\n");
	showBooks(&byName);
	freeList(&byName);

	printf("find by author \"Machado de Assis\" (expected: 2 books):\n");
	List byAuthor = findByAuthor(&reloaded, "Machado de Assis");
	if(byAuthor.first->next == NULL) printf("No book by that author\n");
	showBooks(&byAuthor);
	freeList(&byAuthor);


	printf("\n=== Test 6: load when the file does not exist (expected: Could not load) ===\n");
	remove("data/books.txt");
	List none;
	initList(&none);
	if(loadBooks(&none)) printf("Loaded\n");
	else printf("Could not load\n");
	showBooks(&none);
	freeList(&none);


	printf("\n=== Test 7: the menu (type 1 to show the books, 9 for an invalid option, 0 to exit) ===\n");
	startMenu(&reloaded);


	freeList(&library);
	freeList(&loaded);
	freeList(&reloaded);

	// put the real save file back
	if(hadBackup) rename("data/books.bak", "data/books.txt");

	return 0;
}
