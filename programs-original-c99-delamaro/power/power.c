#include <stdio.h>

int power(int left, int right)
{

	int rslt, i;
	rslt = left;
	if (right == 0) {
		rslt = 1;
	} else {
		for (i = 2; i <= right; i++)
			rslt = rslt * left;
	}
	return rslt;
}

/* ---- main() kept verbatim from the original Delamaro program (power.c) ---- */
/* gcc14 fix: declarations required by gcc >= 14 (no implicit declarations) */
#include <stdlib.h>
int main (int argc, char* argv[])
{
int k,l;
   k = atoi(argv[1]);
   l = atoi(argv[2]);
   printf("The result is: %d\n", power(k,l));
   return 0;
}
