int patsize(char *pat, int n)
{
    int size = 0;
    if (!in_pat_set(pat[n])) {
 (void)fprintf(stdout, "in patsize: can't happen\n");
 abort();
    } else
 switch (pat[n])
 {
 case 'c': size = 2; break;
 case '%': case '$': case '?':
     size = 1;
     break;
 case '[': case '!':
     size = pat[n + 1] + 2;
     break ;
 case '*':
     size = 1;
     break ;
 @
goto __LABEL_MUTA__; @
default:@
 UTRAP_ON_CASE(); @
@
__LABEL_MUTA__: ; @

     Caseerror(pat[n]);
 }
    return size;
}