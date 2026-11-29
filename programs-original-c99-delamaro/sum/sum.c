#include <stdio.h>

int sum(int x[], int size)
{
	int s = 0;
	int i;

	for (i = 0; i < size; i++) {
		s = s + x[i];
	}
	return s;
}

int inArr[100];

/* ---- main() kept verbatim from the original Delamaro program (sum.c) ---- */
/* gcc14 fix: declarations required by gcc >= 14 (no implicit declarations) */
#include <stdlib.h>
int main (int argc, char* argv[])
{
int i;
    
   
	for (i = 1; i < argc; i++) {
		inArr[i - 1] = atoi(argv[i]);
	}
	                  
	printf("The result is: %d\n", sum(inArr, argc - 1));
	return 0;
}
