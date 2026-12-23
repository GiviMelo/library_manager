#include "menu.h"
#include "list.h"
#include "book.h"
#include "storage.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>



static bool readLine(char* buffer, int size){
	if(fgets(buffer, size, stdin) == NULL){
		printf("Error reading the input\n");
		return false;
	}

	if(strchr(buffer, '\n') == NULL){
		// discards the rest of the line
		int c;
		while((c = getchar()) != '\n' && c != EOF);
	} else {
		// removes '\n'
		buffer[strcspn(buffer, "\n")] = '\0';
	}

	return true;

}

static bool readInt(int* res){
	char buffer[50];
	if(readLine(buffer, 50) == false) return false;

	char* rest;
	int number = strtol(buffer, &rest, 10);

	// check whether it is a valid input (only numbers)
	if(rest == buffer || *rest != '\0') return false;

	*res = number;
	
	return true;
}


// pauses and wait for the user to press enter before continue
static void pause(void){
	printf("\nPress enter to continue...\n");
	char buffer[2];
	readLine(buffer, sizeof(buffer));
}


// shows the credit of the project
static void showCredits(void){
	system("clear");
	printf("+-----------------------------------------------------------------------------------+\n");
	printf("| Project by Lucas Rodrigues Givisiez Melo, a Computer Science student at PUC Minas |\n");
	printf("+-----------------------------------------------------------------------------------+\n");

}


// shows the copyright of the project
static void showCopyright(void){
	printf("%s\n", "©2026 Lucas Givisiez. All rights reserved.");
}

// shows the main menu
static void showMenu(void){
	printf("\nOPTIONS MENU\n\n");
	printf("1 - Show the library\n");
	printf("2 - Add a book\n");
	printf("3 - Delete a book\n");
	printf("4 - Edit a book\n");
	printf("\n0 - Exit\n");
	printf("\nChoose an option: ");
}


// ==================================================================================================================

// printing functions

// prints the border of the display table (books)
static void printBorder(void){
	printf("+------+---------------------------------+----------------------+\n");	
}


// prints the header with the infos about each field of the books
static void printBooksHeader(void){
	printf("| %-4s | %-31s | %-20s |\n", "YEAR", "NAME", "AUTHOR");
}


// prints the info about each book
static void printBookRow(Book b){
	printf("| %-4d | %-31.31s | %-20.20s |\n", b.year, b.name, b.author);
}


// =================================================================


static void printIdBorder(void){
	printf("+----+------+---------------------------------+----------------------+\n");
}

static void printBooksIdHeader(void){
	printf("| %-2s | %-4s | %-31s | %-20s |\n", "ID", "YEAR", "NAME", "AUTHOR");
}

static void printBookIdRow(Book b){
	printf("| %-2d | %-4d | %-31.31s | %-20.20s |\n", b.id, b.year, b.name, b.author);
}


// ==================================================================================================================

// display functions

static void showBooksWithId(List* list){
	if(list->first == NULL || list->first->next == NULL){
		printf("Empty list\n");
		return;
	}

	printIdBorder();
	printBooksIdHeader();
	printIdBorder();

	Node* tmp = list->first->next;
	while(tmp != NULL){
		printBookIdRow(tmp->book);
		tmp = tmp->next;
	}

	printIdBorder();


}



static void showBooks(List* list){
	if(list->first == NULL || list->first->next == NULL){
		printf("Empty list\n");
		return;
	}

	printBorder();
	printBooksHeader();
	printBorder();

	Node* tmp = list->first->next;
	while(tmp != NULL){
		printBookRow(tmp->book);
		tmp = tmp->next;
	}

	printBorder();


}


// ==================================================================================================================

// aux functions

static int askBookId(List* list){
	int choosingOption;
	printf("Select by\n 1 - Name\n 2 - Author\n Your answer: ");

	int id = 0;

	if(readInt(&choosingOption) == true){
		char buffer[50];

		List res = {NULL, NULL};

		switch(choosingOption){
			case 1:
				printf("Inform the name of the book: ");
				if(readLine(buffer, sizeof(buffer)) == false || buffer[0] == '\0'){
					printf("Invalid name\n");
					return 0;
				}

				res = findByName(list, buffer);

				break;

			case 2:
				printf("Inform the author of the book: ");
				if(readLine(buffer, sizeof(buffer)) == false || buffer[0] == '\0'){
					printf("Invalid author\n");
					return 0;
				}

				res = findByAuthor(list, buffer);

				break;

			default:
				printf("Invalid option\n");
				return 0;
		}

		if(res.first->next == NULL){
			printf("No book found\n");
			freeList(&res);
			return 0;
		}

		showBooksWithId(&res);
				
		printf("Inform the id of the book you want to select: ");
		if(readInt(&id) == false){
			printf("Invalid id\n");
			freeList(&res);
			return id;
		}

		if(findById(&res, id) == NULL){
			printf("Id not found\n");
			id = 0;
		}

		freeList(&res);
	}

	return id;
}




// ==================================================================================================================

// action functions


// adds a book to the library
static void addBook(List* list){
	Book b = {0};

	char buffer[50];


	// gets the name of the book
	printf("Name of the book: ");
	if(readLine(buffer, sizeof(buffer)) == false || buffer[0] == '\0'){
		printf("Invalid name\n");
		return;
	}

	for(int i=0; i < (int) strlen(buffer); i++){
		if(buffer[i] == ';'){
			printf("Error with the name. ';' is not supported.\n");
			return;
		}
	}

	strcpy(b.name, buffer);


	// gets the author of the book
	printf("Author of the book: ");
	if(readLine(buffer, sizeof(buffer)) == false || buffer[0] == '\0'){
		printf("Invalid author\n");
		return;
	}

	for(int i=0; i < (int) strlen(buffer); i++){
		if(buffer[i] == ';'){
			printf("Error with the author. ';' is not supported.\n");
			return;
		}
	}

	strcpy(b.author, buffer);


	// gets the year of the book
	printf("Year of the book: ");
	if(readInt(&b.year) == false){
		printf("Thats not a valid year\n");
		return;
	}


	// gets the id of the book
	b.id = getNewId();


	// inserts the new book into the list
	if(b.id != -1) {
		insertLast(list, b);
		printf("Book added with success.\n");
	} else {
		printf("Error inserting the book.\n");
	}
}



static void deleteBook(List* list){
	
	int id = askBookId(list);
	if(id == 0) return;

	Node* tmp = findById(list, id);

	char answer[5];
	printf("Delete '%s', %s  (%d)? [y/n]: ", tmp->book.name, tmp->book.author, tmp->book.year);
	if(readLine(answer, sizeof(answer)) == false || answer[0] == '\0'){
		printf("Invalid answer\n");
		return;
	}

	if(answer[0] == 'y' || answer[0] == 'Y'){
		if(removeById(list, id) == true){
			printf("Book removed with success\n");
		} else {
			printf("No book with that id\n");
		}
	} else if(answer[0] == 'n' || answer[0] == 'N'){
		printf("Deleting canceled\n");
	} else {
		printf("Not a valid answer. Deleting canceled for safety.\n");
	}
}


static void editBookMenu(List* list){
	int id = askBookId(list);

	if(id == 0) return;


	Book updated = findById(list, id)->book;

	int opt = 0;
	printf("What to change in the book?\n 1 - name\n 2 - author\n 3 - year\n Your answer: ");
	if(readInt(&opt) == false) {
		printf("Error reading the answer\n");
		return;
	}

	char buffer[50];

	switch(opt){
		case 1:
			printf("Inform the new name: ");
			if(readLine(buffer, sizeof(buffer)) == false || buffer[0] == '\0'){
				printf("Invalid name\n");
				return;
			}

			if(strchr(buffer, ';') != NULL){
				printf("';' is not supported\n");
				return;
			}

			strcpy(updated.name, buffer);

			break;

		case 2:
			printf("Inform the new author: ");
			if(readLine(buffer, sizeof(buffer)) == false || buffer[0] == '\0'){
				printf("Invalid author\n");
				return;
			}


			if(strchr(buffer, ';') != NULL){
				printf("';' is not supported\n");
				return;
			}

			strcpy(updated.author, buffer);

			break;

		case 3: {
			int year;
			printf("Inform the new year: ");
			if(readInt(&year) == false){
				printf("Invalid year\n");
				return;
			}

			updated.year = year;

			break;
		}

		default:
			printf("Invalid option\n");
			return;
	}

	if(editBook(list, updated.id, updated) == false){
		printf("Error editing the book\n");
		return;
	}

	printf("Result:\n");

	printBorder();
	printBookRow(updated);
	printBorder();

}


// ==================================================================================================================

// starts the main menu
void startMenu(List* list){
	system("clear");

	showCredits();

	printf("\n");


	int opt = -1;
	do{
		showMenu();
		if(readInt(&opt) == true){
			switch(opt){
				case 0:
					printf("Thank you for using!\n");
					showCopyright();
					break;
		
				case 1:
					system("clear");
					showBooks(list);
					pause();
					break;
		
				case 2:
					system("clear");
					addBook(list);
					pause();
					break;
		
				case 3:
					system("clear");
					deleteBook(list);
					pause();
					break;
		
				case 4:
					system("clear");
					editBookMenu(list);
					pause();
					break;
	
				default:
					printf("Invalid option\n");
					break;
			}
		} else {
			if(feof(stdin) == 1) break;		
			printf("Invalid option, choose another one\n");
			
		}
	} while(opt != 0);
}


