char *LRS(char s[])
{
 char *pp[100], *lrs = "", *p;
 int N = strlen(s);
 int i = 0;
 @
UTRAP_ON_STAT();@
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