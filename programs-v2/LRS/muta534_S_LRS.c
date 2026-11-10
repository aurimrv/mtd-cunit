char *substr(char *str, int star, int len)
{
 char *st;
 int l;
 l = len - star;
 @
UTRAP_ON_STAT();@

 strncpy(st, &str[star], l);
 st[l] = '\0';
 return st;
}