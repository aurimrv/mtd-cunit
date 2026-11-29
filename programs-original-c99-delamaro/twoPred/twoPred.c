#include <stdio.h>

char twoPred(int x, int y)
{
	int z = 0;
	if (x < y)
		z = 1;
	else
		z = 0;

	if (z && x + y == 10)
		return 'A';
	else
		return 'B';
}

/* ---- main() kept verbatim from the original Delamaro program (twoPred.c) ---- */
/* gcc14 fix: declarations required by gcc >= 14 (no implicit declarations) */
#include <stdlib.h>
int main (int argc, char* argv[])
{
	printf("The result is: %c\n", twoPred(atoi(argv[1]), atoi(argv[2])));
	return 0;
}
