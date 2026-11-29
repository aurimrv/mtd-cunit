char *substr(char *str, int star, int len)
{
 char *st;
 int l;
 l = len - star;
 @
 (st = malloc((sizeof(char)  * l))) ;@

 strncpy(st, &str[star], l);
 st[l] = '\0';
 return st;
}