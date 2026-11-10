char *lcp(char s[], char t[])
{
 int i = 0, n;
 n = minn(strlen(s), strlen(t));
 @
UTRAP_ON_STAT();@
return substr(s, 0, n);
}