#include "menu.h"
#include "list.h"
#include "book.h"
#include "storage.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


static void showCredits(void){
	printf("+-----------------------------------------------------------------------------------+\n");
	printf("| Project by Lucas Rodrigues Givisiez Melo, a Computer Science student at PUC Minas |\n");
	printf("+-----------------------------------------------------------------------------------+\n");

}


static void showCopyright(void){
	printf("%s\n", "©2026 Lucas Givisiez. All rights reserved.");
}


static void showMenu(void){
	printf("\nOPTIONS MENU\n\n");
	printf("1 - Show the library\n");
	printf("2 - Add a book\n");
	printf("3 - Delete a book\n");
	printf("4 - Edit a book\n");
	printf("\n0 - Exit\n");
	printf("\nChoose an option: ");
}


static void printBorder(void){
	printf("+------+---------------------------------+----------------------+\n");	
}


static void printBooksHeader(void){
	printf("| %-4s | %-31s | %-20s |\n", "YEAR", "NAME", "AUTHOR");
}


static void printBookRow(Book b){
	printf("| %-4d | %-31.31s | %-20.20s |\n", b.year, b.name, b.author);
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

static void addBook(List* list){
	Book b = {0};

	char buffer[50];


	// gets the name of the book
	printf("Name of the book: ");
	scanf(" %49[^\n]", buffer);

	for(int i=0; i < (int) strlen(buffer); i++){
		if(buffer[i] == ';'){
			printf("Error with the name. ';' is not supported.\n");
			return;
		}
	}

	strcpy(b.name, buffer);


	// gets the author of the book
	printf("Author of the book: ");
	scanf(" %49[^\n]", buffer);

	for(int i=0; i < (int) strlen(buffer); i++){
		if(buffer[i] == ';'){
			printf("Error with the author. ';' is not supported.\n");
			return;
		}
	}

	strcpy(b.author, buffer);


	// gets the year of the book
	printf("Year of the book: ");
	scanf(" %d", &b.year);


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

void startMenu(List* list){
	showCredits();

	printf("\n");


	int opt = -1;
	do{
		showMenu();
		if(scanf("%d", &opt) == 1){
			switch(opt){
				case 0:
					printf("Thank you for using!\n");
					showCopyright();
					break;
		
				case 1:
					showBooks(list);
					break;
		
				case 2:
					addBook(list);
					break;
		
				case 3:
					
					break;
		
				case 4:
					
					break;
	
				default:
					printf("Invalid option\n");
					break;
			}
		} else {
			printf("Invalid option\n");
			opt = 0;
		}
	} while(opt != 0);
}


