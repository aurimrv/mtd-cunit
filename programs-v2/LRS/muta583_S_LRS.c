char *substr(char *str, int star, int len)
{
 char *st;
 int l;
 @
 (l = (SUCC(len) - star)) ;@

 st = malloc(sizeof(char) * (l + 1));
 strncpy(st, &str[star], l);
 st[l] = '\0';
 return st;
}