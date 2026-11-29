#include <stdio.h>
int takeOut(int a, int b);

void trash(int x)
{
	int m, n, o;

	m = 0;
	if (x > 0)
		m = 4;
	if (x > 5)
		n = 3 * m;
	else
		n = 4 * m;
	o = takeOut(m, n);
	printf("o is: %d\n", o);
}

int takeOut(int a, int b)
{
	int d, e;

	d = 42 * a;
	if (a > 0)
		e = 2 * b + d;
	else
		e = b + d;
	return e;
}

/* ---- main() kept verbatim from the original Delamaro program (trashAndTakeOut.c) ---- */
/* gcc14 fix: declarations required by gcc >= 14 (no implicit declarations) */
#include <stdlib.h>
#include <string.h>
int driver(int tc_number, int argc, char *argv[]);
int main(int argc, char *argv[])
{
    if ( strcmp("-", argv[1]) == 0 )
    {

        driver(atoi(argv[2]), argc, argv);
    }
    else
    {
        driver(0, argc, argv);
    }
    return 0;
}
