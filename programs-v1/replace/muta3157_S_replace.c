void stclose(char *pat, int *j, int lastj)
{
    int jt;
    int jp;
    bool junk;
    @
;@
*j = *j + 1;
    pat[lastj] = '*';
}