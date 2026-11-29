#include <stdio.h>
/* gcc14 fix: declarations required by gcc >= 14 (no implicit declarations) */
void dispatch(int argc, char **argv);

void driver(int tc_number, int argc, char  *argv[])
{

    switch (tc_number)
    {
        case 0:
            dispatch(argc, argv);
            break;
    }
}
