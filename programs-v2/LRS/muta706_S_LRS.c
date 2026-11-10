char *lcp(char s[], char t[])
{
 int i = 0, n;
 n = minn(strlen(s), strlen(t));
 @
{ int _PROTEUM_LOCAL_VAR_ = 1; @
for (i = 0; i < n; i++) @
 { FALSE_AFTER_N_INTER(2); @
{
  if (s[i] != t[i]) {
   return substr(s, 0, i);
  }
 }
 @
 } @
@
 } @
return substr(s, 0, n);
}