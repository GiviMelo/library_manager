#include "menu.h"

#include <stdio.h>
#include <stdlib.h>


void showCredits(void){
	printf("+------------------------------------------------------------------------------------+\n");
	printf("| Project by Lucas Rodrigues Givisiez Melo, a Computer Science student at PUC Minas |\n");
	printf("+------------------------------------------------------------------------------------+\n");

}


void showCopyright(void){
	printf("%s\n", "©2026 Lucas Givisiez. All rights reserved.");
}


void showMenu(void){
	printf("OPTIONS MENU\n\n");
	printf("1 - Show the library\n");
	printf("2 - Add a book\n");
	printf("3 - Delete a book\n");
	printf("4 - Edit a book\n");
	printf("\n0 - Exit\n");
}
