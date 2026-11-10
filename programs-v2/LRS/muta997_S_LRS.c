char *LRS(char s[])
{
 char *pp[100], *lrs = "", *p;
 int N = strlen(s);
 int i = 0;
 @
{ int _PROTEUM_LOCAL_VAR_ = 1; @
for (i = 0; i < N; i++) @
 { FALSE_AFTER_N_INTER(2); @
{
  p = substr(s, i, N);
  pp[i] = p;
 }
 @
 } @
@
 } @
sort(pp, N);
 for (i = 0; i < N - 1; i++) {
  char *str;
  str = lcp(pp[i], pp[i + 1]);
  if (strlen(str) > strlen(lrs)) {
   lrs = str;
  }
 }
 return lrs;
}