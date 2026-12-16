#include "menu.h"
#include "list.h"
#include "book.h"

#include <stdio.h>
#include <stdlib.h>


void showCredits(void){
	printf("+-----------------------------------------------------------------------------------+\n");
	printf("| Project by Lucas Rodrigues Givisiez Melo, a Computer Science student at PUC Minas |\n");
	printf("+-----------------------------------------------------------------------------------+\n");

}


void showCopyright(void){
	printf("%s\n", "©2026 Lucas Givisiez. All rights reserved.");
}


void showMenu(void){
	printf("\nOPTIONS MENU\n\n");
	printf("1 - Show the library\n");
	printf("2 - Add a book\n");
	printf("3 - Delete a book\n");
	printf("4 - Edit a book\n");
	printf("\n0 - Exit\n");
	printf("\nChoose an option: \n");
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


void printBorder(void){
	printf("+------+---------------------------------+----------------------+\n");	
}

void printBooksHeader(void){
	printf("| %-4s | %-31s | %-20s |\n", "YEAR", "NAME", "AUTHOR");
}


void printBookRow(Book b){
	printf("| %-4d | %-31.31s | %-20.20s |\n", b.year, b.name, b.author);
}

void showBooks(List* list){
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
