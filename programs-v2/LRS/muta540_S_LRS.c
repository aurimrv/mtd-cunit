char *substr(char *str, int star, int len)
{
 char *st;
 int l;
 @
 (l = (TRAP_ON_NEGATIVE(len) - star)) ;@

 st = malloc(sizeof(char) * (l + 1));
 strncpy(st, &str[star], l);
 st[l] = '\0';
 return st;
}