char *lcp(char s[], char t[])
{
 int i = 0, n;
 @
UTRAP_ON_STAT();@

 for (i = 0; i < n; i++) {
  if (s[i] != t[i]) {
   return substr(s, 0, i);
  }
 }
 return substr(s, 0, n);
}