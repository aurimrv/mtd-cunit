#include <stdio.h>

void checkIt(int a, int b, int c)
{
	if (a && (b || c)) {
		printf("P is true\n");
	} else {
		printf("P isn't true\n");
	}
}

/* ---- main() kept verbatim from the original Delamaro program (checkIt.c) ---- */
/* gcc14 fix: declarations required by gcc >= 14 (no implicit declarations) */
#include <stdlib.h>
int main(int argc, char* argv[])
{
	checkIt(atoi(argv[1]), atoi(argv[2]), atoi(argv[3]));
	return 0;
}
