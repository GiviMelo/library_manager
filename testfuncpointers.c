#include <stdio.h>
#include <stdlib.h>

int add(int a, int b){ return a+b;}
int multiply(int a, int b){ return a*b;}


int run(int (*op)(int, int), int a, int b){
	int res = op(a, b);
	return res;
}


int main(){

	int (*op) (int, int);

	int opt;
	scanf("%d", &opt);

	int res;
	if(opt == 1) res = run(add, 3, 4);
	else if(opt == 2) res = run(multiply, 3, 4);
	else {
		printf("Invalid option\n");
		return 1;
	}

	printf("%d\n", res);

	return 0;
}
