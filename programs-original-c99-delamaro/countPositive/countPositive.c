#include <stdio.h>

int countPositive(int x[], int length)
{
	int count = 0;
	int i;

	for (i = 0; i < length; i++) {
		if (x[i] >= 0) {
			count++;
		}
	}
	return count;
}

/* ---- merge shim: declarations the original main()/driver.c rely on but programs-c99-clean no longer defines ---- */
int inArr[100];   /* from original countPositive.c; used by main() */

/* ---- main() kept verbatim from the original Delamaro program (countPositive.c) ---- */
/* gcc14 fix: declarations required by gcc >= 14 (no implicit declarations) */
#include <stdlib.h>
int main(int argc, char* argv[])
{
   	int i;


	for (i = 1; i < argc; i++) {
		inArr[i - 1] = atoi(argv[i]);
	}	
	printf("Number of positive numbers is: %d\n", countPositive(inArr, argc - 1));
	return 0;
}
