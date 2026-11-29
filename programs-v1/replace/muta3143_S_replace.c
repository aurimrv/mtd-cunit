void stclose(char *pat, int *j, int lastj)
{
    int jt;
    int jp;
    bool junk;
    @
{ int _PROTEUM_LOCAL_VAR_ = 1; @
for (jp = *j - 1; jp >= lastj ; jp--)
    @
 { FALSE_AFTER_N_INTER(2); @
{
 jt = jp + 1;
 junk = addstr(pat[jp], pat, &jt, 100);
    }
    @
 } @
@
 } @
*j = *j + 1;
    pat[lastj] = '*';
}