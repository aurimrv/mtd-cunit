#include <stdio.h>
/* gcc14 fix: declarations required by gcc >= 14 (no implicit declarations) */
#include <stdlib.h>
void trash(int x);
int takeOut(int a, int b);


/*Driver function for trashAndTakeOut*/
int driver(int tc_number, int argc, char* argv[])
{

   switch (tc_number)
   {
        case 0:
            trash(atoi(argv[1]));
            break;
        
        case 1:
            printf("%d\n", takeOut(atoi(argv[3]), atoi(argv[4])) );
            break;
   }
   return 0;   /* UB fix: driver() is declared int but had no return; main() ignores the value */
}