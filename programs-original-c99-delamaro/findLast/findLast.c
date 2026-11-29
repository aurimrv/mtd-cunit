#include <stdio.h>

int findLast(int x[], int y, int size)
{				
	int i;

	for (i = size - 1; i >= 0; i--) {
		if (x[i] == y) {
			return i;
		}
	}
	return -1;
}

/* ---- merge shim: declarations the original main()/driver.c rely on but programs-c99-clean no longer defines ---- */
int inArr[20];   /* from original findLast.c; used by main() */

/* ---- main() kept verbatim from the original Delamaro program (findLast.c) ---- */
/* gcc14 fix: declarations required by gcc >= 14 (no implicit declarations) */
#include <stdlib.h>
int main (int argc, char* argv[])
{  /* Driver method for findLastZero
   // Read an array from standard input, call numZero() */

   int i, size, integer;

   if (argc <= 2)
   {
      printf ("Usage: findLast integer v1 [v2] [v3] ... \n");
      return 0;
   }

   size = argc - 2;
   integer = atoi(argv[1]);
   for (i = 0; i < size; i++)
   {
         inArr[i] = atoi(argv[i+2]);
   }
   printf("The index of the last element equals %d is %d\n", integer,  findLast (inArr, integer, size));
}
