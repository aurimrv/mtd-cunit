char *substr(char *str, int star, int len)
{
 char *st;
 int l;
 l = len - star;
 st = malloc(sizeof(char) * (l + 1));
 strncpy(st, &str[star], l);
 @
 (st[TRAP_ON_POSITIVE(l)] = '\0') ;@

 return st;
}