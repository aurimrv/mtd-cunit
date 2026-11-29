#include <stdio.h>
#include "replace.h"
/* gcc14 fix: declarations required by gcc >= 14 (no implicit declarations) */
int getpat(char *arg, char *pat);
bool getsub(char *arg, char *sub);
void change(char *pat, char *sub);

extern FILE* mystdin;

void driver(int tc_number, int argc, char  *argv[])
{
   string pat, sub;
   bool result;
   FILE* fp;
 

   switch (tc_number)
   {
        case 0:
	    result = getpat(argv[1], pat);
 	    result = getsub(argv[2], sub);
	    fp = fopen(argv[3], "r");
	    mystdin = fp;
	    /* merge shim: programs-c99-clean get_line() reads stdin instead of mystdin */
	    if (fp != NULL && freopen(argv[3], "r", stdin) == NULL) return;
   	    change(pat, sub);
        break;
   }
}
