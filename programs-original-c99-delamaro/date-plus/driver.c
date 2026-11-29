


#include <stdio.h>

extern int argc;
extern char **argv;

/* merge shim: mirrors only the argument-advancing logic of incrdate() (no date
   arithmetic) so printdate() receives the same remaining arguments as in the
   original program. Unit-lookup failures make incrdate() exit before this runs. */
static int dp_consumed(int ac, char **av)
{
    int n = 2;
    ac -= 2;
    av += 2;
    while (ac > 0 && ((**av == '.') || (**av == '-') || (**av == '+') ||
                      (**av >= '0' && **av <= '9'))) {
        av += 2;
        ac -= 2;
        n += 2;
    }
    return n;
}

int incrdate(int argc, char **argv);
int printdate(int argc, char **argv);

void driver(int tc_number, int Argc, char *Argv[])
{
int i;

    switch (tc_number)
    {
        case 0:
            argc = Argc;
            argv = Argv;
            /* merge shim: programs-c99-clean incrdate()/printdate() take (argc, argv)
               explicitly instead of sharing the global argv cursor. Pass the full
               vector to incrdate(), then hand printdate() the arguments the original
               incrdate() would have left unconsumed. */
            incrdate(argc, argv);
            {
                int n = dp_consumed(argc, argv);
                printdate(argc - n, argv + n);
            }
            break;
    }
}

